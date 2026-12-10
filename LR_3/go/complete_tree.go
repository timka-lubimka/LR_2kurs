package main

type completeNode struct {
	value       int
	left, right *completeNode
}

// CompleteTree fills each level from left to right.
type CompleteTree struct {
	root  *completeNode
	count int
}

func (t *CompleteTree) nodeAt(index int) *completeNode {
	if index == 1 {
		return t.root
	}
	parent := t.nodeAt(index / 2)
	if index%2 == 0 {
		return parent.left
	}
	return parent.right
}

func (t *CompleteTree) Insert(value int) {
	node := &completeNode{value: value}
	index := t.count + 1
	if index == 1 {
		t.root = node
	} else {
		parent := t.nodeAt(index / 2)
		if index%2 == 0 {
			parent.left = node
		} else {
			parent.right = node
		}
	}
	t.count++
}
func (t *CompleteTree) Contains(v int) bool {
	if t.root == nil {
		return false
	}
	q := []*completeNode{t.root}
	for len(q) > 0 {
		n := q[0]
		q = q[1:]
		if n.value == v {
			return true
		}
		if n.left != nil {
			q = append(q, n.left)
		}
		if n.right != nil {
			q = append(q, n.right)
		}
	}
	return false
}
func (t *CompleteTree) IsComplete() bool {
	if t.root == nil {
		return true
	}
	q := []*completeNode{t.root}
	missing := false
	for len(q) > 0 {
		n := q[0]
		q = q[1:]
		for _, child := range []*completeNode{n.left, n.right} {
			if child == nil {
				missing = true
			} else {
				if missing {
					return false
				}
				q = append(q, child)
			}
		}
	}
	return true
}
func (t *CompleteTree) LevelOrder() []int {
	a := []int{}
	if t.root == nil {
		return a
	}
	q := []*completeNode{t.root}
	for len(q) > 0 {
		n := q[0]
		q = q[1:]
		a = append(a, n.value)
		if n.left != nil {
			q = append(q, n.left)
		}
		if n.right != nil {
			q = append(q, n.right)
		}
	}
	return a
}
func (t *CompleteTree) Size() int { return t.count }
func (t *CompleteTree) Clear()    { t.root = nil; t.count = 0 }
