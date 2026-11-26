package main

import (
	"bufio"
	"fmt"
	"io"
	"strconv"
	"strings"
	"unicode"
)

func readOperations(input *bufio.Reader) ([]string, error) {
	// Пропускаем пробелы перед списком или счётчиком.
	for {
		ch, _, err := input.ReadRune()
		if err != nil {
			return nil, err
		}
		if !unicode.IsSpace(ch) {
			input.UnreadRune()
			break
		}
	}
	first, _ := input.Peek(1)
	if first[0] == '[' {
		input.ReadByte()
		list, err := input.ReadString(']')
		if err != nil {
			return nil, fmt.Errorf("expected closing ]")
		}
		list = strings.TrimSuffix(list, "]")
		list = strings.ReplaceAll(list, ",", " ")
		return strings.Fields(list), nil
	}
	var count int
	if _, err := fmt.Fscan(input, &count); err != nil || count < 0 {
		return nil, fmt.Errorf("expected operation count or [operations]")
	}
	operations := []string{}
	for i := 0; i < count; i++ {
		var operation string
		if _, err := fmt.Fscan(input, &operation); err != nil {
			return nil, err
		}
		operations = append(operations, operation)
	}
	return operations, nil
}

func baseball(r io.Reader) error {
	in := bufio.NewReader(r)
	operations, err := readOperations(in)
	if err != nil {
		return err
	}
	var scores Stack
	var total int64
	for _, operation := range operations {
		switch operation {
		case "C":
			lastScore, ok := scores.pop()
			if !ok {
				return fmt.Errorf("C requires score")
			}
			score, _ := strconv.ParseInt(lastScore, 10, 64)
			total -= score
		case "D":
			if scores.top == nil {
				return fmt.Errorf("D requires score")
			}
			score, _ := strconv.ParseInt(scores.top.value, 10, 64)
			score *= 2
			scores.push(strconv.FormatInt(score, 10))
			total += score
		case "+":
			if scores.top == nil || scores.top.next == nil {
				return fmt.Errorf("+ requires two scores")
			}
			lastScore, _ := strconv.ParseInt(scores.top.value, 10, 64)
			previousScore, _ := strconv.ParseInt(scores.top.next.value, 10, 64)
			score := lastScore + previousScore
			scores.push(strconv.FormatInt(score, 10))
			total += score
		default:
			score, err := strconv.ParseInt(operation, 10, 64)
			if err != nil || score <= 0 {
				return fmt.Errorf("score must be positive integer")
			}
			scores.push(operation)
			total += score
		}
	}
	fmt.Println(total)
	return nil
}
