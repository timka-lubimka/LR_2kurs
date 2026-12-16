package main

type doublyNode struct {
	value      string
	prev, next *doublyNode
}
type DoublyList struct {
	head, tail *doublyNode
	count      int
}

func (l *DoublyList) Size() int   { return l.count }
func (l *DoublyList) Empty() bool { return l.count == 0 }
func (l *DoublyList) PushFront(v string) {
	a := &doublyNode{value: v, next: l.head}
	if l.head != nil {
		l.head.prev = a
	} else {
		l.tail = a
	}
	l.head = a
	l.count++
}
func (l *DoublyList) PushBack(v string) {
	a := &doublyNode{value: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = a
	} else {
		l.head = a
	}
	l.tail = a
	l.count++
}
func (l *DoublyList) unlink(n *doublyNode) {
	if n.prev != nil {
		n.prev.next = n.next
	} else {
		l.head = n.next
	}
	if n.next != nil {
		n.next.prev = n.prev
	} else {
		l.tail = n.prev
	}
	l.count--
}
func (l *DoublyList) PopBack() (string, bool) {
	if l.tail == nil {
		return "", false
	}
	v := l.tail.value
	l.unlink(l.tail)
	return v, true
}
func (l *DoublyList) InsertBefore(t, v string) bool {
	for n := l.head; n != nil; n = n.next {
		if n.value == t {
			a := &doublyNode{value: v, prev: n.prev, next: n}
			if n.prev != nil {
				n.prev.next = a
			} else {
				l.head = a
			}
			n.prev = a
			l.count++
			return true
		}
	}
	return false
}
func (l *DoublyList) InsertAfter(t, v string) bool {
	for n := l.head; n != nil; n = n.next {
		if n.value == t {
			a := &doublyNode{value: v, prev: n, next: n.next}
			if n.next != nil {
				n.next.prev = a
			} else {
				l.tail = a
			}
			n.next = a
			l.count++
			return true
		}
	}
	return false
}
func (l *DoublyList) Erase(v string) bool {
	for n := l.head; n != nil; n = n.next {
		if n.value == v {
			l.unlink(n)
			return true
		}
	}
	return false
}
func (l *DoublyList) Contains(v string) bool {
	for n := l.head; n != nil; n = n.next {
		if n.value == v {
			return true
		}
	}
	return false
}
func (l *DoublyList) Values(reverse bool) []string {
	a := make([]string, 0, l.count)
	if reverse {
		for n := l.tail; n != nil; n = n.prev {
			a = append(a, n.value)
		}
	} else {
		for n := l.head; n != nil; n = n.next {
			a = append(a, n.value)
		}
	}
	return a
}
func (l *DoublyList) Clear() { l.head = nil; l.tail = nil; l.count = 0 }

func (l *DoublyList) PopFront() (string, bool) {
	if l.head == nil {
		return "", false
	}
	value := l.head.value
	l.unlink(l.head)
	return value, true
}

func (l *DoublyList) EraseBefore(target string) bool {
	for node := l.head; node != nil; node = node.next {
		if node.value == target && node.prev != nil {
			l.unlink(node.prev)
			return true
		}
	}
	return false
}

func (l *DoublyList) EraseAfter(target string) bool {
	for node := l.head; node != nil; node = node.next {
		if node.value == target && node.next != nil {
			l.unlink(node.next)
			return true
		}
	}
	return false
}

func (l *DoublyList) Get(index int) (string, bool) {
	if index < 0 || index >= l.count {
		return "", false
	}
	node := l.head
	for i := 0; i < index; i++ {
		node = node.next
	}
	return node.value, true
}
