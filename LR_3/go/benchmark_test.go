package main

import (
	"strconv"
	"testing"
)

func BenchmarkArrayPush(b *testing.B) {
	for i := 0; i < b.N; i++ {
		var a Array
		for j := 0; j < 1000; j++ {
			a.PushBack(strconv.Itoa(j))
		}
	}
}
func BenchmarkSinglyPush(b *testing.B) {
	for i := 0; i < b.N; i++ {
		var l SinglyList
		for j := 0; j < 1000; j++ {
			l.PushBack(strconv.Itoa(j))
		}
	}
}
func BenchmarkHashLinear(b *testing.B) {
	for i := 0; i < b.N; i++ {
		h := NewHashTable(Linear)
		for j := 0; j < 1000; j++ {
			h.Insert(strconv.Itoa(j), "value")
		}
	}
}
func BenchmarkHashDouble(b *testing.B) {
	for i := 0; i < b.N; i++ {
		h := NewHashTable(DoubleHashing)
		for j := 0; j < 1000; j++ {
			h.Insert(strconv.Itoa(j), "value")
		}
	}
}
func BenchmarkBST(b *testing.B) {
	for i := 0; i < b.N; i++ {
		var t BST
		for j := 0; j < 1000; j++ {
			t.Insert((j * 7919) % 1000003)
		}
	}
}
