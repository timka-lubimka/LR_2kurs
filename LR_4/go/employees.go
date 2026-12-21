package main

import (
	"fmt"
	"math/rand"
	"reflect"
	"strconv"
	"strings"
	"sync"
	"time"
)

type departmentTotal struct {
	sum, count int64
}

func processParts(size, parts int, parallel bool, process func(part, begin, end int)) {
	if !parallel {
		process(0, 0, size)
		return
	}
	var done sync.WaitGroup
	done.Add(parts)
	for i := 0; i < parts; i++ {
		go func(i int) {
			defer done.Done()
			process(i, size*i/parts, size*(i+1)/parts)
		}(i)
	}
	done.Wait()
}

func aboveAverage(employees []employee, workers int, parallel bool) []int {
	parts := min(workers, max(1, len(employees)))
	local := make([]map[string]departmentTotal, parts)
	processParts(len(employees), parts, parallel, func(part, begin, end int) {
		totals := make(map[string]departmentTotal)
		for _, e := range employees[begin:end] {
			total := totals[e.department]
			total.sum += e.salary
			total.count++
			totals[e.department] = total
		}
		local[part] = totals
	})
	totals := make(map[string]departmentTotal)
	for _, table := range local {
		for department, subtotal := range table {
			total := totals[department]
			total.sum += subtotal.sum
			total.count += subtotal.count
			totals[department] = total
		}
	}
	matches := make([][]int, parts)
	processParts(len(employees), parts, parallel, func(part, begin, end int) {
		for i := begin; i < end; i++ {
			e := employees[i]
			total := totals[e.department]
			if e.salary*total.count > total.sum {
				matches[part] = append(matches[part], i)
			}
		}
	})
	var result []int
	for _, part := range matches {
		result = append(result, part...)
	}
	return result
}

func runEmployees() {
	fmt.Print("Employees (0..1000000), workers (1..64), input (1 manual, 2 generated)\n> ")
	var count, workers, mode int
	if _, err := fmt.Fscan(input, &count, &workers, &mode); err != nil {
		return
	}
	if count < 0 || count > 1000000 || workers < 1 || workers > 64 || (mode != 1 && mode != 2) {
		fmt.Println("Invalid parameters")
		return
	}
	employees := make([]employee, count)
	random := rand.New(rand.NewSource(19))
	if mode == 1 && count > 0 {
		input.ReadString('\n')
	}
	for i := range employees {
		if mode == 2 {
			employees[i] = employee{
				fmt.Sprintf("Employee %d", i+1), "Specialist",
				fmt.Sprintf("Department %d", i%10+1), int64(30000 + random.Intn(170001)),
			}
			continue
		}
		fmt.Print("Enter name | position | department | salary in whole units\n> ")
		line, err := input.ReadString('\n')
		if err != nil {
			return
		}
		fields := strings.Split(strings.TrimSpace(line), "|")
		if len(fields) != 4 {
			fmt.Println("Invalid employee")
			return
		}
		for j := range fields {
			fields[j] = strings.TrimSpace(fields[j])
		}
		salary, err := strconv.ParseInt(fields[3], 10, 64)
		if err != nil || salary < 0 || salary > 1000000000 || fields[2] == "" {
			fmt.Println("Invalid department or salary")
			return
		}
		employees[i] = employee{fields[0], fields[1], fields[2], salary}
	}
	start := time.Now()
	sequential := aboveAverage(employees, 1, false)
	seq := time.Since(start)
	start = time.Now()
	parallel := aboveAverage(employees, workers, true)
	par := time.Since(start)
	fmt.Printf("Sequential: %s\nParallel: %s\n", seq, par)
	if par > 0 {
		fmt.Printf("Speedup: %.3fx\n", float64(seq)/float64(par))
	}
	match := "no"
	if reflect.DeepEqual(sequential, parallel) {
		match = "yes"
	}
	fmt.Printf("Results match: %s\nAbove department average: %d\n", match, len(parallel))
	fmt.Print("Print matching employees? (1 yes, 0 no)\n> ")
	var show int
	if _, err := fmt.Fscan(input, &show); err == nil && show == 1 {
		for _, i := range parallel {
			e := employees[i]
			fmt.Printf("%s | %s | %s | %d\n", e.name, e.position, e.department, e.salary)
		}
	}
}
