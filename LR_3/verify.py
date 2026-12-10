"""Build the lab and generate HTML results for tests, coverage and benchmarks."""

from collections import defaultdict
from html import escape
import json
import os
from pathlib import Path
import subprocess
import sys

WINDOWS = os.name == "nt"


def workspace():
    path = Path(__file__).resolve().parent
    if WINDOWS and not str(path).isascii():
        import ctypes
        short = ctypes.create_unicode_buffer(32768)
        size = ctypes.windll.kernel32.GetShortPathNameW(str(path), short, len(short))
        if not size or size >= len(short) or not short.value.isascii():
            raise SystemExit("MinGW coverage needs an ASCII workspace path or Windows short names.")
        path = Path(short.value)
    return path


ROOT = workspace()
os.chdir(ROOT)
BIN = Path("bin")
COUNTERS = BIN / "coverage"
REPORTS = Path("otchety html")
MODULES = sorted(Path("cpp/src").glob("*.cpp"))
GO = Path("go")
SUFFIX = ".exe" if WINDOWS else ""
LIMIT = 85


def run(*arguments, cwd=ROOT, status=0):
    cwd = ROOT / cwd
    command = [str(argument) for argument in arguments]
    result = subprocess.run(
        command, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        text=True, encoding="utf-8", errors="replace",
        env={**os.environ, "PYTHONUTF8": "1"},
    )
    if result.returncode != status:
        print(result.stdout)
        raise SystemExit(f"{command[0]} returned {result.returncode}, expected {status}")
    return result.stdout


def executable(name):
    return BIN / (name + SUFFIX)


def compile_cpp(coverage=False):
    flags = ["-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-Icpp/include"]
    flags += ["-O0", "-g", "--coverage", "-fcondition-coverage"] if coverage else ["-O2"]
    directory = COUNTERS if coverage else BIN
    objects = []
    for path in MODULES:
        obj = directory / (path.stem + ".o")
        run("g++", *flags, "-c", path, "-o", obj)
        objects.append(obj)

    names = ("lr3-cpp", "benchmark-cpp")
    if coverage:
        names = ("covered-cpp", "covered-benchmark")
    for source, name in zip(("main", "benchmark"), names):
        run("g++", *flags, "cpp/" + source + ".cpp", *objects, "-o", directory / executable(name).name)
    if not coverage:
        return

    prefix = Path("cpp/tests")
    boost = "-lboost_unit_test_framework" + ("-mt" if WINDOWS else "")
    tests = (
        ("test-boost", ("tests.cpp", "serialization_test.cpp"), ("-DBOOST_TEST_DYN_LINK", boost)),
        ("test-gtest", ("tests_gtest.cpp",), ("-lgtest_main", "-lgtest", "-pthread")),
        ("test-catch2", ("tests_catch2.cpp",), ("-lCatch2Main", "-lCatch2")),
    )
    for name, sources, libraries in tests:
        run("g++", *flags, *(prefix / s for s in sources), *objects, *libraries,
            "-o", directory / executable(name).name)


def page(name, title, body):
    path = REPORTS / name
    path.write_text(f"""<!doctype html>
<html lang="ru"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>{title}</title>
<style>
body{{font:16px/1.5 system-ui,sans-serif;max-width:950px;margin:2.5rem auto;padding:0 1rem;color:#17233a}}
a{{color:#204e85}} table{{border-collapse:collapse;width:100%}} td,th{{padding:.5rem;border-bottom:1px solid #d6deea;text-align:left}}
pre{{overflow:auto;background:#f0f3f8;padding:1rem;border-radius:.4rem}} h2{{margin-top:2rem}}
</style><main><h1>{title}</h1>{body}</main></html>
""", encoding="utf-8")


def coverage_cpp():
    folder = REPORTS / "cpp"
    folder.mkdir(exist_ok=True)
    summary = BIN / "cpp-coverage.json"
    run(sys.executable, "-m", "gcovr", "--root", ".", "--filter",
        r"^cpp/(?:include/|src/|main\.cpp$|benchmark\.cpp$)",
        "--html-nested", folder / "index.html", "--json-summary", summary, COUNTERS)
    data = json.loads(summary.read_text(encoding="utf-8"))
    by_file = {item["filename"]: item for item in data["files"]}
    required = MODULES + [Path("cpp/main.cpp"), Path("cpp/benchmark.cpp")]
    for path in required:
        if path.as_posix() not in by_file:
            raise SystemExit(f"Missing coverage for {path}")
    values = {name: (item["line_covered"], item["line_total"]) for name, item in by_file.items()}
    return values, data


def coverage_go():
    folder = REPORTS / "go"
    folder.mkdir(exist_ok=True)
    profile = BIN / "go.out"
    run("go", "tool", "cover", "-html=" + str(profile.resolve()),
        "-o", (folder / "source.html").resolve(), cwd=GO)
    files = defaultdict(lambda: [0, 0])
    for row in profile.read_text(encoding="utf-8").splitlines()[1:]:
        location, statements, hits = row.split()
        name = location.split(":", 1)[0].split("/")[-1]
        files[name][0] += int(statements) if int(hits) else 0
        files[name][1] += int(statements)
    for source in GO.glob("*.go"):
        if not source.name.endswith("_test.go") and source.name not in files:
            raise SystemExit(f"Missing coverage for {source}")
    return dict(files)


def totals(files):
    return sum(hit for hit, _ in files.values()), sum(size for _, size in files.values())


def percentage(count):
    hit, size = count
    return 100 * hit / size if size else 0


def main():
    BIN.mkdir(exist_ok=True)
    if sys.argv[1:] == ["build"]:
        compile_cpp()
        run("go", "build", "-o", executable("lr3-go").resolve(), ".", cwd=GO)
        print("Build passed.")
        return
    if sys.argv[1:]:
        raise SystemExit("Usage: python verify.py [build]")

    REPORTS.mkdir(exist_ok=True)
    COUNTERS.mkdir(exist_ok=True)
    for counter in COUNTERS.glob("*.gcda"):
        counter.unlink()

    print("C++: compile and test", flush=True)
    compile_cpp(coverage=True)
    logs = {
        "Boost.Test": run(COUNTERS / executable("test-boost").name, "--report_level=short", "--log_level=test_suite"),
        "Google Test": run(COUNTERS / executable("test-gtest").name),
        "Catch2": run(COUNTERS / executable("test-catch2").name),
    }
    app = COUNTERS / executable("covered-cpp").name
    run(app)
    for mode in ("binary", "text"):
        snapshot = BIN / ("cpp-" + mode + ".dat")
        run(app, "save", mode, snapshot)
        output = run(app, "load", mode, snapshot)
        if output.count("variant=19") != 2:
            raise SystemExit("C++ CLI lost a hash value")
        run(app, "load", mode, BIN / "does-not-exist", status=1)
    run(app, "load", "unknown", "unused", status=1)
    run(app, "save", "unknown", "unused", status=1)
    run(app, "bad", status=2)
    run(COUNTERS / executable("covered-benchmark").name)
    run(COUNTERS / executable("covered-benchmark").name, "0", status=1)

    print("Go: test", flush=True)
    logs["Go testing и testify"] = run("go", "test", "./...", "-v", "-count=1",
                                     "-coverprofile=" + str((BIN / "go.out").resolve()), cwd=GO)
    print("C++ / Go: lint and benchmark", flush=True)
    run("clang-tidy", *MODULES, "cpp/main.cpp", "cpp/benchmark.cpp",
        "--checks=-*,clang-analyzer-*", "--warnings-as-errors=*", "--",
        "-std=c++17", "-Icpp/include")
    run("go", "vet", "./...", cwd=GO)
    unformatted = run("gofmt", "-l", ".").strip()
    if unformatted:
        raise SystemExit("Go files need formatting: " + unformatted)

    compile_cpp()
    cpp_app, go_app = executable("lr3-cpp"), executable("lr3-go")
    run("go", "build", "-o", str(go_app.resolve()), ".", cwd=GO)
    for mode in ("binary", "text"):
        snapshot = BIN / ("cross-" + mode + ".dat")
        run(cpp_app, "save", mode, snapshot)
        if run(go_app, "load", mode, snapshot).count("{variant 19}") != 2:
            raise SystemExit("Go could not restore C++ hash entries")
        run(go_app, "save", mode, snapshot)
        if run(cpp_app, "load", mode, snapshot).count("variant=19") != 2:
            raise SystemExit("C++ could not restore Go hash entries")
    logs["Интеграционные проверки"] = (
        "C++ и Go сохранили и прочитали пары ключ–значение друг друга в обоих форматах.\n"
        "Проверки clang-tidy, go vet и gofmt прошли."
    )
    logs["Бенчмарк C++"] = run(executable("benchmark-cpp"), "1000")
    logs["Бенчмарк Go"] = run("go", "test", "-run", "^$", "-bench", ".",
                             "-benchmem", "-benchtime=100x", cwd=GO)

    print("HTML coverage reports", flush=True)
    cpp, summary = coverage_cpp()
    go = coverage_go()
    logs_page = "".join(f"<h2>{escape(title)}</h2><pre>{escape(log)}</pre>"
                        for title, log in logs.items())
    page("tests.html", "Результаты тестов и бенчмарков", logs_page)
    conditions = {item["filename"]: (item["condition_covered"], item["condition_total"])
                  for item in summary["files"] if item.get("condition_percent") is not None}
    rows = []
    for language, files in (("C++", cpp), ("Go", go)):
        for name, count in sorted(files.items()):
            hit, size = count
            condition = f"{percentage(conditions[name]):.2f}%" if name in conditions else "—"
            rows.append(f"<tr><td>{language}</td><td>{escape(name)}</td>"
                        f"<td>{hit}/{size}</td><td>{percentage(count):.2f}%</td>"
                        f"<td>{condition}</td></tr>")
    body = (f'<p><a href="cpp/index.html">C++</a> · {percentage(totals(cpp)):.2f}% строк. '
            f'<a href="go/source.html">Go</a> · {percentage(totals(go)):.2f}% операторов.</p>'
            '<p><a href="tests.html">Результаты тестов и бенчмарков</a> · '
            '<a href="report.html">Учебный отчёт с UML</a></p>'
            f'<p>Порог по каждому файлу и по проекту составляет {LIMIT}%. '
            f'Покрытие условий C++ по GCC составляет {summary["condition_percent"]:.2f}%. '
            f'Доля всех инструментированных переходов GCC, включая автоматически '
            f'созданные переходы обработки исключений, составляет {summary["branch_percent"]:.2f}%.</p>'
            '<table><thead><tr><th>Язык</th><th>Файл</th><th>Покрыто</th>'
            '<th>Доля</th><th>Условия C++</th></tr></thead><tbody>'
            + "".join(rows) + "</tbody></table>")
    page("index.html", "Покрытие тестами · ЛР 3", body)
    low = [f"{name}: {percentage(count):.2f}%" for name, count in (cpp | go).items()
           if percentage(count) < LIMIT]
    if percentage(totals(conditions)) < LIMIT:
        low.append(f"C++ conditions: {percentage(totals(conditions)):.2f}%")
    if low:
        raise SystemExit("Below 85%: " + ", ".join(low))
    print(f"C++ {percentage(totals(cpp)):.2f}%, Go {percentage(totals(go)):.2f}%. Checks passed.")


if __name__ == "__main__":
    main()

