package main

type queueNode struct {
	value string
	next  *queueNode
}

type Queue struct {
	head *queueNode
	tail *queueNode
	size int
}

func (q *Queue) Enqueue(value string) {
	node := &queueNode{value: value}
	if q.tail == nil {
		q.head = node
	} else {
		q.tail.next = node
	}
	q.tail = node
	q.size++
}

func (q *Queue) Dequeue() (string, bool) {
	if q.head == nil {
		return "", false
	}
	value := q.head.value
	q.head = q.head.next
	if q.head == nil {
		q.tail = nil
	}
	q.size--
	return value, true
}

func (q *Queue) Front() (string, bool) {
	if q.head == nil {
		return "", false
	}
	return q.head.value, true
}

func (q *Queue) Size() int   { return q.size }
func (q *Queue) Empty() bool { return q.size == 0 }

func (q *Queue) Values() []string {
	values := make([]string, 0, q.size)
	for node := q.head; node != nil; node = node.next {
		values = append(values, node.value)
	}
	return values
}

func (q *Queue) Clear() { *q = Queue{} }
