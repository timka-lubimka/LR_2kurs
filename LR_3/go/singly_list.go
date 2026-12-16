package main

type singlyNode struct {
	value string
	next  *singlyNode
}

type SinglyList struct {
	head, tail *singlyNode
	count      int
}

func (l *SinglyList) Size() int   { return l.count }
func (l *SinglyList) Empty() bool { return l.count == 0 }
func (l *SinglyList) PushFront(v string) {
	n := &singlyNode{value: v, next: l.head}
	l.head = n
	if l.tail == nil {
		l.tail = n
	}
	l.count++
}
func (l *SinglyList) PushBack(v string) {
	n := &singlyNode{value: v}
	if l.tail == nil {
		l.head = n
	} else {
		l.tail.next = n
	}
	l.tail = n
	l.count++
}
func (l *SinglyList) PopFront() (string, bool) {
	if l.head == nil {
		return "", false
	}
	v := l.head.value
	l.unlink(nil, l.head)
	return v, true
}
func (l *SinglyList) Front() (string, bool) {
	if l.head == nil {
		return "", false
	}
	return l.head.value, true
}
func (l *SinglyList) Contains(v string) bool {
	for n := l.head; n != nil; n = n.next {
		if n.value == v {
			return true
		}
	}
	return false
}
func (l *SinglyList) InsertAfter(t, v string) bool {
	for n := l.head; n != nil; n = n.next {
		if n.value == t {
			a := &singlyNode{value: v, next: n.next}
			n.next = a
			if l.tail == n {
				l.tail = a
			}
			l.count++
			return true
		}
	}
	return false
}
func (l *SinglyList) Erase(v string) bool {
	var p *singlyNode
	for n := l.head; n != nil; n = n.next {
		if n.value == v {
			l.unlink(p, n)
			return true
		}
		p = n
	}
	return false
}
func (l *SinglyList) Values() []string {
	a := make([]string, 0, l.count)
	for n := l.head; n != nil; n = n.next {
		a = append(a, n.value)
	}
	return a
}
func (l *SinglyList) Clear() { l.head = nil; l.tail = nil; l.count = 0 }

func (l *SinglyList) unlink(previous, node *singlyNode) {
	if previous == nil {
		l.head = node.next
	} else {
		previous.next = node.next
	}
	if node == l.tail {
		l.tail = previous
	}
	l.count--
}

func (l *SinglyList) PopBack() (string, bool) {
	if l.tail == nil {
		return "", false
	}
	var previous *singlyNode
	for node := l.head; node != l.tail; node = node.next {
		previous = node
	}
	value := l.tail.value
	l.unlink(previous, l.tail)
	return value, true
}

func (l *SinglyList) InsertBefore(target, value string) bool {
	for link := &l.head; *link != nil; link = &(*link).next {
		if (*link).value == target {
			*link = &singlyNode{value: value, next: *link}
			l.count++
			return true
		}
	}
	return false
}

func (l *SinglyList) EraseBefore(target string) bool {
	var previous *singlyNode
	for node := l.head; node != nil && node.next != nil; node = node.next {
		if node.next.value == target {
			l.unlink(previous, node)
			return true
		}
		previous = node
	}
	return false
}

func (l *SinglyList) EraseAfter(target string) bool {
	for node := l.head; node != nil && node.next != nil; node = node.next {
		if node.value == target {
			l.unlink(node, node.next)
			return true
		}
	}
	return false
}

func (l *SinglyList) Get(index int) (string, bool) {
	if index < 0 || index >= l.count {
		return "", false
	}
	node := l.head
	for i := 0; i < index; i++ {
		node = node.next
	}
	return node.value, true
}
