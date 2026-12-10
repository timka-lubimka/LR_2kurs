package main

import (
	"fmt"
	"os"
)

func show(s *Snapshot) {
	fmt.Println("LR-3 variant 19 | Go")
	fmt.Println("Array:", s.Array.Values())
	fmt.Println("Stack (top first):", s.Stack.Values())
	fmt.Println("Queue (first to leave first):", s.Queue.Values())
	fmt.Println("Singly linked list:", s.Singly.Values())
	fmt.Println("Doubly linked list:", s.Doubly.Values(false))
	fmt.Println("Hash (linear):", s.Linear.Entries())
	fmt.Println("Hash (double):", s.DoubleHash.Entries())
	fmt.Println("Complete tree:", s.Complete.LevelOrder())
	fmt.Println("BST right view:", s.BST.RightView())
}
func run(args []string) error {
	s := NewSnapshot()
	if len(args) == 3 && args[0] == "load" {
		switch args[1] {
		case "binary":
			if err := s.LoadBinary(args[2]); err != nil {
				return err
			}
		case "text":
			if err := s.LoadText(args[2]); err != nil {
				return err
			}
		default:
			return fmt.Errorf("format must be binary or text")
		}
	} else {
		for _, v := range []string{"19", "C++", "Go"} {
			s.Array.PushBack(v)
		}
		s.Singly.PushBack("first")
		s.Doubly.PushBack("second")
		s.Stack.Push("A")
		s.Stack.Push("B")
		s.Queue.Enqueue("first")
		s.Queue.Enqueue("second")
		s.Queue.Enqueue("third")
		s.Linear.Insert("variant", "19")
		s.DoubleHash.Insert("variant", "19")
		for _, v := range []int{8, 3, 10, 1, 6, 14, 4} {
			s.Complete.Insert(v)
			s.BST.Insert(v)
		}
		if len(args) == 3 && args[0] == "save" {
			switch args[1] {
			case "binary":
				if err := s.SaveBinary(args[2]); err != nil {
					return err
				}
			case "text":
				if err := s.SaveText(args[2]); err != nil {
					return err
				}
			default:
				return fmt.Errorf("format must be binary or text")
			}
			fmt.Println("Saved:", args[2])
		} else if len(args) != 0 {
			return fmt.Errorf("usage: lr3-go [save|load] [binary|text] filename")
		}
	}
	show(s)
	return nil
}
func main() {
	if err := run(os.Args[1:]); err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
}
