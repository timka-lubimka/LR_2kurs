package main

import (
	"reflect"
	"strconv"
	"testing"
)

func equal[T comparable](t *testing.T, got, want T) {
	t.Helper()
	if got != want {
		t.Fatalf("got %v, want %v", got, want)
	}
}
func equalSlice[T comparable](t *testing.T, got, want []T) {
	t.Helper()
	if !reflect.DeepEqual(got, want) {
		t.Fatalf("got %#v, want %#v", got, want)
	}
}
func TestArray(t *testing.T) {
	var a Array
	equal(t, a.Size(), 0)
	equal(t, a.Empty(), true)
	equal(t, a.Erase(0), false)
	equal(t, a.Set(0, "x"), false)
	equal(t, a.Insert(-1, "x"), false)
	equal(t, a.Insert(1, "x"), false)
	_, ok := a.At(0)
	equal(t, ok, false)
	equal(t, a.Contains("x"), false)
	for i := 0; i < 40; i++ {
		a.PushBack(strconv.Itoa(i))
	}
	equal(t, a.Size(), 40)
	equal(t, a.Empty(), false)
	equal(t, a.Insert(0, "first"), true)
	equal(t, a.Insert(41, "last"), true)
	equal(t, a.Insert(3, "inside"), true)
	x, ok := a.At(3)
	equal(t, ok, true)
	equal(t, x, "inside")
	equal(t, a.Set(3, "changed"), true)
	x, ok = a.At(3)
	equal(t, x, "changed")
	equal(t, a.Contains("changed"), true)
	equal(t, a.Erase(0), true)
	equal(t, a.Erase(a.Size()-1), true)
	equal(t, a.Erase(1), true)
	equal(t, a.Size(), 40)
	equal(t, len(a.Values()), 40)
	a.Clear()
	equal(t, a.Empty(), true)
	equalSlice(t, a.Values(), []string{})
}
func TestSingly(t *testing.T) {
	var l SinglyList
	equal(t, l.Size(), 0)
	equal(t, l.Empty(), true)
	_, ok := l.PopFront()
	equal(t, ok, false)
	_, ok = l.Front()
	equal(t, ok, false)
	equal(t, l.Contains("no"), false)
	equal(t, l.Erase("x"), false)
	equal(t, l.InsertAfter("x", "y"), false)
	l.PushFront("one")
	v, ok := l.PopFront()
	equal(t, v, "one")
	equal(t, ok, true)
	equal(t, l.Empty(), true)
	l.PushBack("a")
	l.PushBack("b")
	l.PushFront("start")
	equal(t, l.InsertAfter("b", "end"), true)
	equal(t, l.InsertAfter("start", "middle"), true)
	equalSlice(t, l.Values(), []string{"start", "middle", "a", "b", "end"})
	v, ok = l.Front()
	equal(t, v, "start")
	equal(t, l.Contains("a"), true)
	equal(t, l.Erase("middle"), true)
	equal(t, l.Erase("start"), true)
	equal(t, l.Erase("end"), true)
	equal(t, l.Erase("not found"), false)
	equal(t, l.Size(), 2)
	l.Clear()
	equal(t, l.Empty(), true)
	l.PushBack("new")
	v, ok = l.Front()
	equal(t, v, "new")
	equal(t, l.Erase("new"), true)
	equal(t, l.Empty(), true)
}
func TestDoubly(t *testing.T) {
	var l DoublyList
	equal(t, l.Empty(), true)
	_, ok := l.PopBack()
	equal(t, ok, false)
	equal(t, l.Erase("no"), false)
	equal(t, l.InsertBefore("no", "x"), false)
	equal(t, l.InsertAfter("no", "x"), false)
	equal(t, l.Contains("x"), false)
	l.PushFront("x")
	v, ok := l.PopBack()
	equal(t, v, "x")
	equal(t, ok, true)
	l.PushBack("B")
	l.PushFront("A")
	l.PushBack("D")
	equal(t, l.InsertAfter("B", "C"), true)
	equal(t, l.InsertBefore("A", "0"), true)
	equal(t, l.InsertAfter("D", "E"), true)
	equal(t, l.InsertBefore("D", "X"), true)
	equalSlice(t, l.Values(false), []string{"0", "A", "B", "C", "X", "D", "E"})
	equalSlice(t, l.Values(true), []string{"E", "D", "X", "C", "B", "A", "0"})
	equal(t, l.Contains("B"), true)
	equal(t, l.Erase("0"), true)
	equal(t, l.Erase("E"), true)
	equal(t, l.Erase("C"), true)
	equal(t, l.Size(), 4)
	l.Clear()
	equal(t, l.Empty(), true)
	l.PushBack("only")
	equal(t, l.Erase("only"), true)
}
func TestStackAndQueue(t *testing.T) {
	var s Stack
	equal(t, s.Size(), 0)
	equal(t, s.Empty(), true)
	_, ok := s.Pop()
	equal(t, ok, false)
	_, ok = s.Top()
	equal(t, ok, false)
	s.Push("first")
	s.Push("second")
	equalSlice(t, s.Values(), []string{"second", "first"})
	v, ok := s.Top()
	equal(t, ok, true)
	equal(t, v, "second")
	v, ok = s.Pop()
	equal(t, v, "second")
	v, ok = s.Pop()
	equal(t, v, "first")
	s.Push("x")
	s.Clear()
	equal(t, s.Empty(), true)

	var q Queue
	equal(t, q.Empty(), true)
	_, ok = q.Dequeue()
	equal(t, ok, false)
	_, ok = q.Front()
	equal(t, ok, false)
	q.Enqueue("A")
	q.Enqueue("B")
	equal(t, q.Size(), 2)
	v, ok = q.Front()
	equal(t, v, "A")
	equal(t, ok, true)
	equalSlice(t, q.Values(), []string{"A", "B"})
	v, ok = q.Dequeue()
	equal(t, v, "A")
	q.Enqueue("C")
	v, ok = q.Dequeue()
	equal(t, v, "B")
	v, ok = q.Dequeue()
	equal(t, v, "C")
	equal(t, q.Empty(), true)
	q.Enqueue("after drain")
	v, ok = q.Front()
	equal(t, ok, true)
	equal(t, v, "after drain")
	q.Clear()
	equal(t, q.Size(), 0)
	_, ok = q.Dequeue()
	equal(t, ok, false)
	for _, value := range []string{"A", "B", "C", "D"} {
		q.Enqueue(value)
	}
	q.Dequeue()
	q.Dequeue()
	for _, value := range []string{"E", "F", "G"} {
		q.Enqueue(value)
	}
	equalSlice(t, q.Values(), []string{"C", "D", "E", "F", "G"})
}
func TestHash(t *testing.T) {
	for _, mode := range []Probing{Linear, DoubleHashing} {
		h := NewHashTable(mode)
		equal(t, h.Mode(), mode)
		equal(t, h.Empty(), true)
		equal(t, h.Contains("no"), false)
		equal(t, h.Erase("no"), false)
		equal(t, h.Insert("first", ""), true)
		equal(t, h.Insert("first", ""), false)
		equal(t, h.Insert("", ""), true)
		equal(t, h.Size(), 2)
		equal(t, h.Contains("first"), true)
		equal(t, h.Erase("first"), true)
		equal(t, h.Erase("first"), false)
		equal(t, h.Insert("first", ""), true)
		equalSlice(t, h.Values(), []string{"", "first"})
		h.Clear()
		equal(t, h.Empty(), true)
		for i := 0; i < 250; i++ {
			equal(t, h.Insert("key"+strconv.Itoa(i), strconv.Itoa(i)), true)
		}
		equal(t, h.Size(), 250)
		if h.Stats().Capacity <= 17 {
			t.Fatal("hash resize missing")
		}
		for i := 0; i < 250; i++ {
			equal(t, h.Contains("key"+strconv.Itoa(i)), true)
		}
		for i := 0; i < 250; i += 2 {
			equal(t, h.Erase("key"+strconv.Itoa(i)), true)
		}
		for i := 0; i < 250; i += 2 {
			equal(t, h.Contains("key"+strconv.Itoa(i)), false)
		}
		for i := 0; i < 250; i += 2 {
			equal(t, h.Insert("key"+strconv.Itoa(i), strconv.Itoa(i)), true)
		}
		equal(t, h.Size(), 250)
		if h.Stats().Probes == 0 {
			t.Fatal("missing stats")
		}
	}
}
func TestHashKeyValue(t *testing.T) {
	for _, mode := range []Probing{Linear, DoubleHashing} {
		h := NewHashTable(mode)
		_, found := h.Get("absent")
		equal(t, found, false)
		equal(t, h.Update("absent", "new"), false)
		for i := 0; i < 80; i++ {
			equal(t, h.Insert(strconv.Itoa(i), strconv.Itoa(2*i)), true)
		}
		equal(t, h.Insert("3", "duplicate"), false)
		value, found := h.Get("3")
		equal(t, found, true)
		equal(t, value, "6")
		equal(t, h.Update("3", "updated"), true)
		value, found = h.Get("3")
		equal(t, found, true)
		equal(t, value, "updated")
		equal(t, h.Erase("3"), true)
		_, found = h.Get("3")
		equal(t, found, false)
		equal(t, h.Insert("3", ""), true)
		value, found = h.Get("3")
		equal(t, found, true)
		equal(t, value, "")
	}
}

func TestHashZeroValue(t *testing.T) {
	var h HashTable
	equal(t, h.Insert("x", ""), true)
	equal(t, h.Contains("x"), true)
	equal(t, h.Erase("x"), true)
	equal(t, h.Empty(), true)
	equal(t, isPrime(1), false)
	equal(t, isPrime(2), true)
	equal(t, isPrime(9), false)
}
func TestTrees(t *testing.T) {
	var c CompleteTree
	equal(t, c.Size(), 0)
	equal(t, c.IsComplete(), true)
	equal(t, c.Contains(1), false)
	equalSlice(t, c.LevelOrder(), []int{})
	for _, x := range []int{8, 3, 10, 1, 6, 14, 4} {
		c.Insert(x)
	}
	equal(t, c.IsComplete(), true)
	equal(t, c.Size(), 7)
	equal(t, c.Contains(14), true)
	equal(t, c.Contains(99), false)
	equalSlice(t, c.LevelOrder(), []int{8, 3, 10, 1, 6, 14, 4})
	c.Clear()
	equal(t, c.Size(), 0)
	c.Insert(10)
	equal(t, c.Contains(10), true)
	// Deliberately mutate the internal nodes to check negative completeness.
	c.root.right = &completeNode{value: 99}
	c.root.left = nil
	equal(t, c.IsComplete(), false)
	var b BST
	equal(t, b.Size(), 0)
	equal(t, b.Contains(10), false)
	equalSlice(t, b.InOrder(), []int{})
	equalSlice(t, b.PreOrder(), []int{})
	equalSlice(t, b.RightView(), []int{})
	equal(t, b.Insert(8), true)
	equal(t, b.Insert(8), false)
	for _, x := range []int{3, 10, 1, 6, 14, 4} {
		equal(t, b.Insert(x), true)
	}
	equal(t, b.Size(), 7)
	equal(t, b.Contains(6), true)
	equal(t, b.Contains(999), false)
	equalSlice(t, b.InOrder(), []int{1, 3, 4, 6, 8, 10, 14})
	equalSlice(t, b.PreOrder(), []int{8, 3, 1, 6, 4, 10, 14})
	equalSlice(t, b.RightView(), []int{8, 10, 14, 4})
	b.Clear()
	equal(t, b.Size(), 0)
	b.Insert(1)
	equalSlice(t, b.RightView(), []int{1})
}

type listOperations interface {
	PushBack(string)
	InsertBefore(string, string) bool
	EraseBefore(string) bool
	EraseAfter(string) bool
	Erase(string) bool
	PopFront() (string, bool)
	PopBack() (string, bool)
	Get(int) (string, bool)
	Size() int
}

func TestListOperationsFromLR1(t *testing.T) {
	check := func(t *testing.T, list listOperations) {
		_, ok := list.PopFront()
		equal(t, ok, false)
		_, ok = list.PopBack()
		equal(t, ok, false)
		_, ok = list.Get(0)
		equal(t, ok, false)
		_, ok = list.Get(-1)
		equal(t, ok, false)
		equal(t, list.InsertBefore("missing", "X"), false)
		equal(t, list.EraseBefore("missing"), false)
		equal(t, list.EraseAfter("missing"), false)

		list.PushBack("B")
		equal(t, list.InsertBefore("B", "A"), true)
		list.PushBack("D")
		equal(t, list.InsertBefore("D", "C"), true)
		equal(t, list.InsertBefore("missing", "X"), false)
		value, ok := list.Get(2)
		equal(t, ok, true)
		equal(t, value, "C")
		_, ok = list.Get(4)
		equal(t, ok, false)
		equal(t, list.EraseBefore("A"), false)
		equal(t, list.EraseAfter("D"), false)
		equal(t, list.EraseBefore("D"), true)
		equal(t, list.EraseAfter("A"), true)
		value, ok = list.PopBack()
		equal(t, ok, true)
		equal(t, value, "D")
		value, ok = list.PopFront()
		equal(t, ok, true)
		equal(t, value, "A")

		list.PushBack("single")
		value, ok = list.PopBack()
		equal(t, ok, true)
		equal(t, value, "single")
		list.PushBack("same")
		list.PushBack("same")
		equal(t, list.EraseBefore("same"), true)
		equal(t, list.Erase("same"), true)
		list.PushBack("A")
		list.PushBack("B")
		equal(t, list.EraseAfter("A"), true)
		list.PushBack("C")
		equal(t, list.EraseBefore("C"), true)
		value, ok = list.Get(0)
		equal(t, ok, true)
		equal(t, value, "C")
		equal(t, list.Size(), 1)
	}
	t.Run("singly", func(t *testing.T) {
		check(t, &SinglyList{})
	})
	t.Run("doubly", func(t *testing.T) {
		list := &DoublyList{}
		check(t, list)
		list.PushBack("D")
		list.PushBack("E")
		equal(t, list.EraseBefore("E"), true)
		equalSlice(t, list.Values(true), []string{"E", "C"})
	})
}
