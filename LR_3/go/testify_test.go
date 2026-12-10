package main

import (
	"github.com/stretchr/testify/require"
	"testing"
)

// Testify runs together with the standard Go tests.
func TestWithTestify(t *testing.T) {
	a := new(Array)
	a.PushBack("variant 19")
	require.Equal(t, []string{"variant 19"}, a.Values())
	h := NewHashTable(DoubleHashing)
	require.True(t, h.Insert("test", ""))
	require.True(t, h.Contains("test"))
	require.False(t, h.Insert("test", ""))
	var bst BST
	for _, v := range []int{8, 3, 10, 1, 6, 14, 4} {
		bst.Insert(v)
	}
	require.Equal(t, []int{8, 10, 14, 4}, bst.RightView())
}
