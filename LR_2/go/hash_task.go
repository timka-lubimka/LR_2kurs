package main

import (
	"fmt"
	"io"
)

func hash_task(input io.Reader) error {
	var n int
	if _, err := fmt.Fscan(input, &n); err != nil || n < 0 {
		return fmt.Errorf("expected pair count >= 0")
	}
	linear, doubled := newHashTable(false), newHashTable(true)
	for i := 0; i < n; i++ {
		var key, value string
		if _, err := fmt.Fscan(input, &key, &value); err != nil {
			return err
		}
		linear.put(key, value)
		doubled.put(key, value)
	}
	var q int
	if _, err := fmt.Fscan(input, &q); err != nil || q < 0 {
		return fmt.Errorf("expected query count >= 0")
	}
	for i := 0; i < q; i++ {
		var command, key, value string
		if _, err := fmt.Fscan(input, &command, &key); err != nil {
			return err
		}
		switch command {
		case "SET":
			if _, err := fmt.Fscan(input, &value); err != nil {
				return err
			}
			linear.put(key, value)
			doubled.put(key, value)
		case "GET":
			value, found := linear.get(key)
			other, ok := doubled.get(key)
			if found != ok || (found && value != other) {
				return fmt.Errorf("tables disagree")
			}
			if found {
				fmt.Println(value)
			} else {
				fmt.Println("NOT_FOUND")
			}
		case "DEL":
			linear.remove(key)
			doubled.remove(key)
		default:
			return fmt.Errorf("use SET, GET or DEL")
		}
	}
	fmt.Printf("Linear probing: count=%d probes=%d\n", linear.count, linear.probes)
	fmt.Printf("Double hashing: count=%d probes=%d\n", doubled.count, doubled.probes)
	return nil
}
