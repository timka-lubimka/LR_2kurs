package main

type bstNode struct {
	value       int
	left, right *bstNode
}

// BST uses integer keys and ignores duplicates, as in LR-2 right_view.
type BST struct {
	root  *bstNode
	count int
}

func (t *BST) Insert(v int) bool {
	cur := &t.root
	for *cur != nil {
		if (*cur).value == v {
			return false
		}
		if v < (*cur).value {
			cur = &(*cur).left
		} else {
			cur = &(*cur).right
		}
	}
	*cur = &bstNode{value: v}
	t.count++
	return true
}
func (t *BST) Contains(v int) bool {
	n := t.root
	for n != nil {
		if n.value == v {
			return true
		}
		if v < n.value {
			n = n.left
		} else {
			n = n.right
		}
	}
	return false
}
func (t *BST) InOrder() []int {
	a := []int{}
	var walk func(*bstNode)
	walk = func(n *bstNode) {
		if n == nil {
			return
		}
		walk(n.left)
		a = append(a, n.value)
		walk(n.right)
	}
	walk(t.root)
	return a
}
func (t *BST) PreOrder() []int {
	a := []int{}
	var walk func(*bstNode)
	walk = func(n *bstNode) {
		if n == nil {
			return
		}
		a = append(a, n.value)
		walk(n.left)
		walk(n.right)
	}
	walk(t.root)
	return a
}
func (t *BST) RightView() []int {
	a := []int{}
	if t.root == nil {
		return a
	}
	q := []*bstNode{t.root}
	for len(q) > 0 {
		count := len(q)
		for i := 0; i < count; i++ {
			n := q[0]
			q = q[1:]
			if i == count-1 {
				a = append(a, n.value)
			}
			if n.left != nil {
				q = append(q, n.left)
			}
			if n.right != nil {
				q = append(q, n.right)
			}
		}
	}
	return a
}
func (t *BST) Size() int { return t.count }
func (t *BST) Clear()    { t.root = nil; t.count = 0 }
