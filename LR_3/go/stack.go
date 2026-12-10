package main

// Stack is a LIFO collection over a singly-linked list.
type Stack struct{ list SinglyList }

func (s *Stack) Push(v string)       { s.list.PushFront(v) }
func (s *Stack) Pop() (string, bool) { return s.list.PopFront() }
func (s *Stack) Top() (string, bool) { return s.list.Front() }
func (s *Stack) Size() int           { return s.list.Size() }
func (s *Stack) Empty() bool         { return s.list.Empty() }
func (s *Stack) Values() []string    { return s.list.Values() }
func (s *Stack) Clear()              { s.list.Clear() }
