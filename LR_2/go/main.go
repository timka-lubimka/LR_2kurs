package main

import (
	"bufio"
	"fmt"
	"io"
	"os"
	"strings"
)

func main() {
	if len(os.Args) < 2 {
		runMenu()
		return
		runMenu()
		return
	}
	var err error
	switch os.Args[1] {
	case "baseball":
		err = baseball(os.Stdin)
	case "set_commands":
		file, query := "", ""
		for i := 2; i < len(os.Args); i++ {
			if os.Args[i] == "--file" && i+1 < len(os.Args) {
				i++
				file = os.Args[i]
			} else if os.Args[i] == "--query" && i+1 < len(os.Args) {
				i++
				query = os.Args[i]
			}
		}
		err = set_commands(file, query)
	case "set_partition":
		err = set_partition(os.Stdin)
	case "subsets":
		err = subsets(os.Stdin)
	case "right_view":
		err = right_view(os.Stdin)
	case "hash_task":
		err = hash_task(os.Stdin)
	case "lru_task":
		err = lru_task(os.Stdin)
	default:
		err = fmt.Errorf("unknown task %s", strings.TrimSpace(os.Args[1]))
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, "ERROR:", err)
		os.Exit(1)
	}
}

func runMenu() {
	input := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("\nЛАБОРАТОРНАЯ РАБОТА №2 — ВАРИАНТ 19\n" +
			"1. Бейсбол\n2. Множество\n3. Разбиение на группы с равной суммой\n" +
			"4. Все подмножества\n5. Правый вид дерева\n6. Хеширование\n7. LRU-кэш\n0. Выход\nВыберите задание: ")
		var choice int
		_, err := fmt.Fscan(input, &choice)
		if err == io.EOF {
			return
		}
		input.ReadString('\n')
		if err != nil {
			fmt.Println("Введите число от 0 до 7.")
			continue
		}
		switch choice {
		case 0:
			return
		case 1:
			fmt.Println("Введите список [5, 2, C, D, +] или количество операций и сами операции:")
			err = baseball(input)
		case 2:
			fmt.Println("Введите имя файла множества:")
			file, readErr := input.ReadString('\n')
			if readErr != nil && len(file) == 0 {
				return
			}
			fmt.Println("Введите SETADD значение, SETDEL значение или SET_AT значение:")
			query, readErr := input.ReadString('\n')
			if readErr != nil && len(query) == 0 {
				return
			}
			err = set_commands(strings.TrimSpace(file), strings.TrimSpace(query))
		case 3:
			fmt.Println("Введите количество чисел, сумму одной группы, затем различные натуральные числа:")
			err = set_partition(input)
		case 4:
			fmt.Println("Введите количество элементов (0–20), затем различные элементы:")
			err = subsets(input)
		case 5:
			fmt.Println("Введите количество чисел, затем значения для вставки в дерево:")
			err = right_view(input)
		case 6:
			fmt.Println("Введите число пар, затем пары ключ значение. Затем число команд и команды SET ключ значение, GET ключ или DEL ключ:")
			err = hash_task(input)
		case 7:
			fmt.Println("Введите вместимость кэша и количество команд. Затем команды SET ключ значение или GET ключ:")
			err = lru_task(input)
		default:
			fmt.Println("Введите число от 0 до 7.")
			continue
		}
		if err != nil {
			fmt.Println("Ошибка:", err)
		}
		if choice != 2 {
			input.ReadString('\n')
		}
	}
}
