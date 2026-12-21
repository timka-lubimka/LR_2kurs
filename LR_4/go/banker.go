package main

import (
	"fmt"
	"slices"
)

type banker struct {
	available []int
	allocated [][]int
	maximum   [][]int
}

func (b *banker) need(p int) []int {
	missing := make([]int, len(b.available))
	for j := range missing {
		missing[j] = b.maximum[p][j] - b.allocated[p][j]
	}
	return missing
}

func fits(wanted, free []int) bool {
	for j, amount := range wanted {
		if amount > free[j] {
			return false
		}
	}
	return true
}

func readRow(row []int) bool {
	for j := range row {
		_, err := fmt.Fscan(input, &row[j])
		if err != nil || row[j] < 0 || row[j] > 1000000 {
			fmt.Println("Введите целые числа от 0 до 1000000.")
			return false
		}
	}
	return true
}

func (b *banker) readData() bool {
	fmt.Print("Число процессов и число видов ресурсов (от 1 до 100)\n> ")
	var processes, resources int
	if _, err := fmt.Fscan(input, &processes, &resources); err != nil {
		return false
	}
	if processes < 1 || processes > 100 || resources < 1 || resources > 100 {
		fmt.Println("Оба числа должны быть от 1 до 100.")
		return false
	}
	b.available = make([]int, resources)
	b.allocated = make([][]int, processes)
	b.maximum = make([][]int, processes)
	fmt.Printf("В каждой строке введите %d чисел.\nСвободно > ", resources)
	if !readRow(b.available) {
		return false
	}
	for p := range b.allocated {
		b.allocated[p] = make([]int, resources)
		b.maximum[p] = make([]int, resources)
		fmt.Printf("P%d  Уже выдано > ", p)
		if !readRow(b.allocated[p]) {
			return false
		}
		fmt.Printf("P%d  Максимум   > ", p)
		if !readRow(b.maximum[p]) {
			return false
		}
		if !fits(b.allocated[p], b.maximum[p]) {
			fmt.Println("Выдано больше максимума.")
			return false
		}
	}
	return true
}

func (b *banker) checkSafety() bool {
	work := slices.Clone(b.available)
	finished := make([]bool, len(b.allocated))
	completed := 0
	order := ""

	fmt.Println("\nСвободно", work)
	for p := range b.allocated {
		fmt.Printf("P%d  Выдано %v  Максимум %v  Ещё нужно %v\n",
			p, b.allocated[p], b.maximum[p], b.need(p))
	}

	fmt.Println("\nПроверяем, кто сможет завершиться")
	for completed < len(b.allocated) {
		progress := false
		for p, row := range b.allocated {
			if finished[p] || !fits(b.need(p), work) {
				continue
			}
			for j, amount := range row {
				work[j] += amount
			}
			finished[p] = true
			progress = true
			if completed > 0 {
				order += " -> "
			}
			order += fmt.Sprintf("P%d", p)
			completed++
			fmt.Printf("%d. P%d вернёт %v  Свободно станет %v\n", completed, p, row, work)
		}
		if !progress {
			fmt.Println("Оставшимся процессам не хватает ресурсов. Безопасного порядка нет.")
			return false
		}
	}
	fmt.Println("Безопасный порядок ", order)
	return true
}

func (b *banker) request(p int, amount []int) {
	if !fits(amount, b.need(p)) {
		fmt.Printf("Отказ. Запрос превышает потребность P%d.\n", p)
		return
	}
	if !fits(amount, b.available) {
		fmt.Printf("Отказ. Свободно только %v.\n", b.available)
		return
	}

	trial := *b
	trial.available = slices.Clone(b.available)
	trial.allocated = slices.Clone(b.allocated)
	trial.allocated[p] = slices.Clone(b.allocated[p])
	for j, value := range amount {
		trial.available[j] -= value
		trial.allocated[p][j] += value
	}
	fmt.Printf("\nПроверка возможной выдачи %v процессу P%d\n", amount, p)
	if trial.checkSafety() {
		*b = trial
		fmt.Print("Запрос одобрен. ")
	} else {
		fmt.Print("Запрос отклонён. ")
	}
	fmt.Printf("Сейчас свободно %v.\n", b.available)
}

func runBanker() {
	bank := banker{
		available: []int{3, 3, 2},
		allocated: [][]int{{0, 1, 0}, {2, 0, 0}, {3, 0, 2}, {2, 1, 1}, {0, 0, 2}},
		maximum:   [][]int{{7, 5, 3}, {3, 2, 2}, {9, 0, 2}, {2, 2, 2}, {4, 3, 3}},
	}
	fmt.Print("\nАлгоритм банкира\n1. Готовый пример\n2. Ввести данные\n0. Назад\n> ")
	var mode int
	if _, err := fmt.Fscan(input, &mode); err != nil || (mode != 1 && mode != 2) {
		return
	}
	if mode == 2 && !bank.readData() {
		return
	}
	bank.checkSafety()

	for {
		fmt.Printf("\nКто запрашивает ресурсы? Номер от 0 до %d, -1 для выхода\n> ", len(bank.allocated)-1)
		var p int
		if _, err := fmt.Fscan(input, &p); err != nil || p == -1 {
			return
		}
		if p < 0 || p >= len(bank.allocated) {
			fmt.Println("Такого процесса нет.")
			continue
		}
		fmt.Printf("P%d ещё нужно %v. Сколько выдать? Введите %d чисел\n> ", p, bank.need(p), len(bank.available))
		amount := make([]int, len(bank.available))
		if !readRow(amount) {
			return
		}
		bank.request(p, amount)
	}
}
