package main

import (
	"fmt"
	"strings"
)

// Array — аналог класса Array из C++
type Array struct {
	name     string
	data     []string
	capacity int
}

// NewArray — конструктор массива
func NewArray(name string, capacity int) *Array {
	if capacity <= 0 {
		capacity = 10
	}
	return &Array{
		name:     name,
		data:     make([]string, 0, capacity),
		capacity: capacity,
	}
}

func (a *Array) PushBack(value string) {
	if len(a.data) >= a.capacity {
		a.resize()
	}
	a.data = append(a.data, value)
}

func (a *Array) Insert(index int, value string) bool {
	if index < 0 || index > len(a.data) {
		fmt.Println("incorrect")
		return false
	}
	if len(a.data) >= a.capacity {
		a.resize()
	}
	a.data = append(a.data, "")
	copy(a.data[index+1:], a.data[index:])
	a.data[index] = value
	return true
}

func (a *Array) Get(index int) string {
	if index < 0 || index >= len(a.data) {
		fmt.Println("incorrect")
		return ""
	}
	return a.data[index]
}

func (a *Array) Remove(index int) bool {
	if index < 0 || index >= len(a.data) {
		fmt.Println("incorrect")
		return false
	}
	copy(a.data[index:], a.data[index+1:])
	a.data = a.data[:len(a.data)-1]
	return true
}

func (a *Array) Replace(index int, value string) bool {
	if index < 0 || index >= len(a.data) {
		fmt.Println("incorrect")
		return false
	}
	a.data[index] = value
	return true
}

func (a *Array) Length() int {
	return len(a.data)
}

func (a *Array) Print() {
	fmt.Printf("%s = [ ", a.name)
	for i, v := range a.data {
		fmt.Printf("\"%s\"", v)
		if i < len(a.data)-1 {
			fmt.Print(", ")
		}
	}
	fmt.Println(" ]")
}

func (a *Array) resize() {
	newCap := a.capacity * 2
	if newCap == 0 {
		newCap = 10
	}
	newData := make([]string, len(a.data), newCap)
	copy(newData, a.data)
	a.data = newData
	a.capacity = newCap
}

func (a *Array) ToString() string {
	return strings.Join(a.data, " ") + " "
}
