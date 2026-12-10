package main

import (
	"bufio"
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"os"
	"strconv"
	"strings"
)

const maxItems = 1_000_000
const maxString = 1024 * 1024

// Snapshot contains all structures from LR-1/LR-2, including both trees.
type Snapshot struct {
	Array      Array
	Singly     SinglyList
	Doubly     DoublyList
	Stack      Stack
	Queue      Queue
	Linear     *HashTable
	DoubleHash *HashTable
	Complete   CompleteTree
	BST        BST
}

func NewSnapshot() *Snapshot {
	return &Snapshot{Linear: NewHashTable(Linear), DoubleHash: NewHashTable(DoubleHashing)}
}
func (s *Snapshot) Clear() {
	s.Array.Clear()
	s.Singly.Clear()
	s.Doubly.Clear()
	s.Stack.Clear()
	s.Queue.Clear()
	s.Linear.Clear()
	s.DoubleHash.Clear()
	s.Complete.Clear()
	s.BST.Clear()
}
func (s *Snapshot) strings() [][]string {
	return [][]string{s.Array.Values(), s.Singly.Values(), s.Doubly.Values(false), s.Stack.Values(), s.Queue.Values(), hashStrings(s.Linear), hashStrings(s.DoubleHash)}
}
func (s *Snapshot) ints() [][]int { return [][]int{s.Complete.LevelOrder(), s.BST.PreOrder()} }
func hashStrings(table *HashTable) []string {
	strings := make([]string, 0, table.Size()*2)
	for _, entry := range table.Entries() {
		strings = append(strings, entry.Key, entry.Value)
	}
	return strings
}

func restoreHash(table *HashTable, strings []string, pairs bool) {
	if pairs {
		for i := 0; i < len(strings); i += 2 {
			table.Insert(strings[i], strings[i+1])
		}
		return
	}
	for _, key := range strings {
		table.Insert(key, "")
	}
}

func (s *Snapshot) fill(strs [][]string, ints [][]int, pairs bool) error {
	if pairs && (len(strs[5])%2 != 0 || len(strs[6])%2 != 0) {
		return errors.New("hash entry has no value")
	}
	s.Clear()
	for _, v := range strs[0] {
		s.Array.PushBack(v)
	}
	for _, v := range strs[1] {
		s.Singly.PushBack(v)
	}
	for _, v := range strs[2] {
		s.Doubly.PushBack(v)
	}
	for i := len(strs[3]) - 1; i >= 0; i-- {
		s.Stack.Push(strs[3][i])
	}
	for _, v := range strs[4] {
		s.Queue.Enqueue(v)
	}
	restoreHash(s.Linear, strs[5], pairs)
	restoreHash(s.DoubleHash, strs[6], pairs)
	for _, v := range ints[0] {
		s.Complete.Insert(v)
	}
	for _, v := range ints[1] {
		s.BST.Insert(v)
	}
	return nil
}
func writeStrings(w io.Writer, a []string) error {
	if len(a) > maxItems {
		return errors.New("too many values")
	}
	if err := binary.Write(w, binary.LittleEndian, uint32(len(a))); err != nil {
		return err
	}
	for _, s := range a {
		if len(s) > maxString {
			return errors.New("string too long")
		}
		if err := binary.Write(w, binary.LittleEndian, uint32(len(s))); err != nil {
			return err
		}
		if _, err := io.WriteString(w, s); err != nil {
			return err
		}
	}
	return nil
}
func readStrings(r io.Reader) ([]string, error) {
	var count uint32
	if err := binary.Read(r, binary.LittleEndian, &count); err != nil {
		return nil, err
	}
	if count > maxItems {
		return nil, errors.New("too many values")
	}
	a := make([]string, 0, count)
	for i := uint32(0); i < count; i++ {
		var n uint32
		if err := binary.Read(r, binary.LittleEndian, &n); err != nil {
			return nil, err
		}
		if n > maxString {
			return nil, errors.New("string too long")
		}
		b := make([]byte, n)
		if _, err := io.ReadFull(r, b); err != nil {
			return nil, err
		}
		a = append(a, string(b))
	}
	return a, nil
}
func writeInts(w io.Writer, a []int) error {
	if len(a) > maxItems {
		return errors.New("too many values")
	}
	if err := binary.Write(w, binary.LittleEndian, uint32(len(a))); err != nil {
		return err
	}
	for _, v := range a {
		if err := binary.Write(w, binary.LittleEndian, int32(v)); err != nil {
			return err
		}
	}
	return nil
}
func readInts(r io.Reader) ([]int, error) {
	var n uint32
	if err := binary.Read(r, binary.LittleEndian, &n); err != nil {
		return nil, err
	}
	if n > maxItems {
		return nil, errors.New("too many values")
	}
	a := make([]int, 0, n)
	for i := uint32(0); i < n; i++ {
		var v int32
		if err := binary.Read(r, binary.LittleEndian, &v); err != nil {
			return nil, err
		}
		a = append(a, int(v))
	}
	return a, nil
}
func (s *Snapshot) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	if _, err = io.WriteString(f, "LR3B"); err != nil {
		return err
	}
	if err = binary.Write(f, binary.LittleEndian, uint32(2)); err != nil {
		return err
	}
	for _, v := range s.strings() {
		if err = writeStrings(f, v); err != nil {
			return err
		}
	}
	for _, v := range s.ints() {
		if err = writeInts(f, v); err != nil {
			return err
		}
	}
	return f.Close()
}
func (s *Snapshot) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	header := make([]byte, 4)
	if _, err = io.ReadFull(f, header); err != nil {
		return err
	}
	var version uint32
	if err = binary.Read(f, binary.LittleEndian, &version); err != nil {
		return err
	}
	if string(header) != "LR3B" || (version != 1 && version != 2) {
		return errors.New("invalid binary header")
	}
	strs := make([][]string, 7)
	for i := range strs {
		if strs[i], err = readStrings(f); err != nil {
			return err
		}
	}
	ints := make([][]int, 2)
	for i := range ints {
		if ints[i], err = readInts(f); err != nil {
			return err
		}
	}
	return s.fill(strs, ints, version == 2)
}
func writeTextStrings(w io.Writer, a []string) error {
	if len(a) > maxItems {
		return errors.New("too many values")
	}
	if _, err := fmt.Fprintln(w, len(a)); err != nil {
		return err
	}
	for _, s := range a {
		if len(s) > maxString {
			return errors.New("string too long")
		}
		if _, err := fmt.Fprintf(w, "%d\n%s\n", len(s), s); err != nil {
			return err
		}
	}
	return nil
}
func writeTextInts(w io.Writer, a []int) error {
	if len(a) > maxItems {
		return errors.New("too many values")
	}
	if _, err := fmt.Fprintln(w, len(a)); err != nil {
		return err
	}
	for _, v := range a {
		if _, err := fmt.Fprintln(w, v); err != nil {
			return err
		}
	}
	return nil
}
func readLine(r *bufio.Reader) (string, error) {
	v, err := r.ReadString('\n')
	if err == io.EOF && len(v) > 0 {
		return strings.TrimSpace(v), nil
	}
	return strings.TrimSpace(v), err
}
func readCount(r *bufio.Reader) (int, error) {
	line, err := readLine(r)
	if err != nil {
		return 0, err
	}
	n, err := strconv.Atoi(line)
	if err != nil || n < 0 || n > maxItems {
		return 0, errors.New("invalid count")
	}
	return n, nil
}
func readTextStrings(r *bufio.Reader, version int) ([]string, error) {
	n, err := readCount(r)
	if err != nil {
		return nil, err
	}
	a := make([]string, 0, n)
	for i := 0; i < n; i++ {
		var s string
		if version == 1 {
			line, err := readLine(r)
			if err != nil {
				return nil, err
			}
			s, err = strconv.Unquote(line)
			if err != nil {
				return nil, errors.New("invalid string")
			}
		} else {
			line, err := readLine(r)
			if err != nil {
				return nil, err
			}
			length, err := strconv.Atoi(line)
			if err != nil || length < 0 || length > maxString {
				return nil, errors.New("invalid string length")
			}
			data := make([]byte, length)
			if _, err := io.ReadFull(r, data); err != nil {
				return nil, err
			}
			end, err := r.ReadByte()
			if err != nil || end != '\n' {
				return nil, errors.New("truncated string")
			}
			s = string(data)
		}
		if len(s) > maxString {
			return nil, errors.New("string too long")
		}
		a = append(a, s)
	}
	return a, nil
}
func readTextInts(r *bufio.Reader) ([]int, error) {
	n, err := readCount(r)
	if err != nil {
		return nil, err
	}
	a := make([]int, 0, n)
	for i := 0; i < n; i++ {
		line, e := readLine(r)
		if e != nil {
			return nil, e
		}
		v, e := strconv.ParseInt(line, 10, 32)
		if e != nil {
			return nil, errors.New("invalid number")
		}
		a = append(a, int(v))
	}
	return a, nil
}
func (s *Snapshot) SaveText(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	w := bufio.NewWriter(f)
	if _, err = fmt.Fprintln(w, "LR3T 3"); err != nil {
		return err
	}
	for _, v := range s.strings() {
		if err = writeTextStrings(w, v); err != nil {
			return err
		}
	}
	for _, v := range s.ints() {
		if err = writeTextInts(w, v); err != nil {
			return err
		}
	}
	if err = w.Flush(); err != nil {
		return err
	}
	return f.Close()
}
func (s *Snapshot) LoadText(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	r := bufio.NewReader(f)
	header, err := readLine(r)
	if err != nil {
		return err
	}
	version := 3
	switch header {
	case "LR3T 1":
		version = 1
	case "LR3T 2":
		version = 2
	case "LR3T 3":
	default:
		return errors.New("invalid text header")
	}
	strs := make([][]string, 7)
	for i := range strs {
		if strs[i], err = readTextStrings(r, version); err != nil {
			return err
		}
	}
	ints := make([][]int, 2)
	for i := range ints {
		if ints[i], err = readTextInts(r); err != nil {
			return err
		}
	}
	return s.fill(strs, ints, version == 3)
}
