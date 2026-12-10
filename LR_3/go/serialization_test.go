package main

import (
	"bufio"
	"bytes"
	"encoding/binary"
	"io"
	"os"
	"path/filepath"
	"strconv"
	"testing"
)

func filled() *Snapshot {
	s := NewSnapshot()
	for _, v := range []string{"alpha", "space here", "\"quotes\"", ""} {
		s.Array.PushBack(v)
		s.Singly.PushBack(v)
		s.Doubly.PushBack(v)
		s.Queue.Enqueue(v)
	}
	s.Stack.Push("first")
	s.Stack.Push("second")
	s.Linear.Insert("key", "linear value")
	s.Linear.Insert("another", "")
	s.DoubleHash.Insert("key", "double\nvalue")
	s.DoubleHash.Insert("different", "")
	for _, x := range []int{8, 3, 10, 1, 6, 14, 4} {
		s.Complete.Insert(x)
		s.BST.Insert(x)
	}
	return s
}
func sameSnapshot(t *testing.T, a, b *Snapshot) {
	t.Helper()
	aa := a.strings()
	bb := b.strings()
	for i := range aa {
		equalSlice(t, aa[i], bb[i])
	}
	ai, bi := a.ints(), b.ints()
	for i := range ai {
		equalSlice(t, ai[i], bi[i])
	}
	equalSlice(t, a.BST.RightView(), b.BST.RightView())
}
func TestSerialization(t *testing.T) {
	for _, binaryFormat := range []bool{true, false} {
		path := filepath.Join(t.TempDir(), "state.bin")
		s := filled()
		out := NewSnapshot()
		out.Array.PushBack("will clear")
		var err error
		if binaryFormat {
			err = s.SaveBinary(path)
		} else {
			err = s.SaveText(path)
		}
		if err != nil {
			t.Fatal(err)
		}
		if binaryFormat {
			err = out.LoadBinary(path)
		} else {
			err = out.LoadText(path)
		}
		if err != nil {
			t.Fatal(err)
		}
		sameSnapshot(t, s, out)
	}
	for _, binaryFormat := range []bool{true, false} {
		path := filepath.Join(t.TempDir(), "empty")
		a, b := NewSnapshot(), NewSnapshot()
		var err error
		if binaryFormat {
			err = a.SaveBinary(path)
			if err == nil {
				err = b.LoadBinary(path)
			}
		} else {
			err = a.SaveText(path)
			if err == nil {
				err = b.LoadText(path)
			}
		}
		if err != nil {
			t.Fatal(err)
		}
		sameSnapshot(t, a, b)
	}
}
func TestCorruptSerialization(t *testing.T) {
	s := NewSnapshot()
	p := filepath.Join(t.TempDir(), "missing")
	if s.LoadBinary(p) == nil || s.LoadText(p) == nil {
		t.Fatal("missing file accepted")
	}
	if err := s.SaveBinary(filepath.Join(p, "bad")); err == nil {
		t.Fatal("bad write accepted")
	}
	if err := s.SaveText(filepath.Join(p, "bad")); err == nil {
		t.Fatal("bad write accepted")
	}
	cases := []struct {
		data   []byte
		binary bool
	}{
		{[]byte("invalid"), true}, {[]byte("LR3B\x01\x00\x00\x00"), true}, {[]byte("LR3B\x03\x00\x00\x00"), true},
		{append([]byte("LR3B\x01\x00\x00\x00"), []byte{255, 255, 255, 255}...), true},
		{[]byte("bad\n"), false}, {[]byte("LR3T 1\nnoninteger\n"), false}, {[]byte("LR3T 1\n1\nnotquoted\n"), false}, {[]byte("LR3T 1\n1\n\"ok\"\n"), false},
	}
	for i, c := range cases {
		p := filepath.Join(t.TempDir(), strconv.Itoa(i))
		if err := os.WriteFile(p, c.data, 0600); err != nil {
			t.Fatal(err)
		}
		var err error
		if c.binary {
			err = s.LoadBinary(p)
		} else {
			err = s.LoadText(p)
		}
		if err == nil {
			t.Errorf("corrupted data %d accepted", i)
		}
	}
}
func TestHelpersInvalid(t *testing.T) {
	var b bytes.Buffer
	if err := writeStrings(&b, []string{"ok"}); err != nil {
		t.Fatal(err)
	}
	ss, err := readStrings(&b)
	if err != nil {
		t.Fatal(err)
	}
	equalSlice(t, ss, []string{"ok"})
	if _, err = readStrings(&b); err == nil {
		t.Fatal("expected EOF")
	}
	b.Reset()
	if err = writeInts(&b, []int{-10, 0, 100}); err != nil {
		t.Fatal(err)
	}
	a, err := readInts(&b)
	if err != nil {
		t.Fatal(err)
	}
	equalSlice(t, a, []int{-10, 0, 100})
	b.Reset()
	_ = binary.Write(&b, binary.LittleEndian, uint32(2))
	if _, err = readInts(&b); err == nil {
		t.Fatal("expected EOF")
	}
}
func TestCLI(t *testing.T) {
	if err := run(nil); err != nil {
		t.Fatal(err)
	}
	p := filepath.Join(t.TempDir(), "data")
	for _, mode := range []string{"binary", "text"} {
		if err := run([]string{"save", mode, p}); err != nil {
			t.Fatal(err)
		}
		if err := run([]string{"load", mode, p}); err != nil {
			t.Fatal(err)
		}
	}
	for _, a := range [][]string{{"save", "text", p + "/bad"}, {"save", "binary", p + "/bad"}, {"load", "text", p + "notfound"}, {"bad"}, {"save", "bad", p}, {"load", "bad", p}, {"load", "binary", p + "notfound"}} {
		if run(a) == nil {
			t.Fatalf("expected CLI failure for %v", a)
		}
	}
}

func TestTextSpecialCharacters(t *testing.T) {
	source := NewSnapshot()
	for _, value := range []string{"", "line\nbreak", "tab\tvalue", "quote\"", "back\\slash", "Привет", string([]byte{0, 1, 255})} {
		source.Array.PushBack(value)
	}
	path := filepath.Join(t.TempDir(), "special.txt")
	if err := source.SaveText(path); err != nil {
		t.Fatal(err)
	}
	loaded := NewSnapshot()
	if err := loaded.LoadText(path); err != nil {
		t.Fatal(err)
	}
	sameSnapshot(t, source, loaded)
}

func TestLegacyHashAndOddPairs(t *testing.T) {
	path := filepath.Join(t.TempDir(), "data")
	snapshot := NewSnapshot()
	legacy := "LR3T 2\n0\n0\n0\n0\n0\n1\n3\nkey\n0\n0\n0\n"
	if err := os.WriteFile(path, []byte(legacy), 0600); err != nil {
		t.Fatal(err)
	}
	if err := snapshot.LoadText(path); err != nil {
		t.Fatal(err)
	}
	value, found := snapshot.Linear.Get("key")
	equal(t, value, "")
	equal(t, found, true)
	corrupt := "LR3T 3\n0\n0\n0\n0\n0\n0\n1\n1\nk\n0\n0\n"
	if err := os.WriteFile(path, []byte(corrupt), 0600); err != nil {
		t.Fatal(err)
	}
	if snapshot.LoadText(path) == nil {
		t.Fatal("snapshot with an incomplete key/value pair was accepted")
	}
	equal(t, snapshot.Linear.Contains("key"), true)
}

type limitedWriter struct {
	writesLeft int
}

func (w *limitedWriter) Write(data []byte) (int, error) {
	if w.writesLeft == 0 {
		return 0, io.ErrClosedPipe
	}
	w.writesLeft--
	return len(data), nil
}

func TestSerializationWriteErrors(t *testing.T) {
	writers := []struct {
		name   string
		writes int
		save   func(io.Writer) error
	}{
		{"binary strings", 3, func(w io.Writer) error { return writeStrings(w, []string{"abc"}) }},
		{"binary integers", 2, func(w io.Writer) error { return writeInts(w, []int{1}) }},
		{"text strings", 2, func(w io.Writer) error { return writeTextStrings(w, []string{"abc"}) }},
		{"text integers", 2, func(w io.Writer) error { return writeTextInts(w, []int{1}) }},
	}
	for _, writer := range writers {
		t.Run(writer.name, func(t *testing.T) {
			for n := 0; n < writer.writes; n++ {
				equal(t, writer.save(&limitedWriter{writesLeft: n}), io.ErrClosedPipe)
			}
		})
	}
	data := NewSnapshot()
	data.Array.PushBack(string(make([]byte, maxString+1)))
	path := filepath.Join(t.TempDir(), "oversized")
	if data.SaveBinary(path) == nil || data.SaveText(path) == nil {
		t.Fatal("snapshot with an oversized string was saved")
	}
}

func TestSerializationReadErrors(t *testing.T) {
	for _, raw := range []string{"\x01\x00\x00\x00", "\x01\x00\x00\x00\x01\x00\x00\x00", "\x01\x00\x00\x00\xff\xff\xff\xff"} {
		if _, err := readStrings(bytes.NewBufferString(raw)); err == nil {
			t.Fatal("incomplete or oversized binary string accepted")
		}
	}
	for _, raw := range []string{"1\n", "1\nnan\n", "1\n-1\n", "1\n4\nab", "1\n2\nab!"} {
		if _, err := readTextStrings(bufio.NewReader(bytes.NewBufferString(raw)), 3); err == nil {
			t.Fatal("invalid text string accepted")
		}
	}
	for _, raw := range []string{"1\n", "1\nnot-a-number", ""} {
		if _, err := readTextInts(bufio.NewReader(bytes.NewBufferString(raw))); err == nil {
			t.Fatal("invalid text integer accepted")
		}
	}
}
