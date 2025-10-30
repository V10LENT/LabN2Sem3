// structures/stack.go
package main

import (
	"fmt"
	"strings"
)

// SNode — элемент стека
type SNode struct {
	data string
	next *SNode
}

// Stack — аналог класса Stack из C++
type Stack struct {
	name string
	top  *SNode
	size int
}

// NewStack — конструктор стека
func NewStack(name string) *Stack {
	if name == "" {
		name = "default"
	}
	return &Stack{name: name}
}

// Push — добавляет элемент на вершину стека
func (s *Stack) Push(value string) {
	newNode := &SNode{data: value, next: s.top}
	s.top = newNode
	s.size++
}

// Pop — удаляет верхний элемент
func (s *Stack) Pop() bool {
	if s.IsEmpty() {
		fmt.Println("incorrect")
		return false
	}
	s.top = s.top.next
	s.size--
	return true
}

// Read — возвращает значение верхнего элемента
func (s *Stack) Read() string {
	if s.IsEmpty() {
		fmt.Println("incorrect")
		return ""
	}
	return s.top.data
}

// IsEmpty — проверяет, пуст ли стек
func (s *Stack) IsEmpty() bool {
	return s.top == nil
}

// Print — выводит содержимое стека (от вершины к основанию)
func (s *Stack) Print() {
	fmt.Printf("%s = [ ", s.name)
	current := s.top
	for current != nil {
		fmt.Printf("\"%s\"", current.data)
		if current.next != nil {
			fmt.Print(", ")
		}
		current = current.next
	}
	fmt.Println(" ]")
}

// ToString — возвращает строку элементов от низа к верху (для записи в файл)
func (s *Stack) ToString() string {
	// Сначала соберём элементы от вершины к основанию
	var elems []string
	current := s.top
	for current != nil {
		elems = append(elems, current.data)
		current = current.next
	}

	// Теперь перевернём порядок, чтобы получить bottom -> top
	for i, j := 0, len(elems)-1; i < j; i, j = i+1, j-1 {
		elems[i], elems[j] = elems[j], elems[i]
	}

	return strings.Join(elems, " ") + " "
}

// GetName — возвращает имя стека
func (s *Stack) GetName() string {
	return s.name
}
