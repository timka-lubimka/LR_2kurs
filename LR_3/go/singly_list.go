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
	l.head = l.head.next
	if l.head == nil {
		l.tail = nil
	}
	l.count--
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
			if p == nil {
				l.head = n.next
			} else {
				p.next = n.next
			}
			if n == l.tail {
				l.tail = p
			}
			l.count--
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
