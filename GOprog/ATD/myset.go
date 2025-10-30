package main

import (
	"bufio"
	"fmt"
	"os"
	"sort"
	"strconv"
)

type MySet struct {
	data map[int]struct{}
}

func NewMySet() *MySet {
	return &MySet{data: make(map[int]struct{})}
}

func (s *MySet) Insert(value int) {
	if _, exists := s.data[value]; exists {
		fmt.Printf("Элемент %d уже существует во множестве. Добавление пропущено.\n", value)
		return
	}
	s.data[value] = struct{}{}
	fmt.Printf("Элемент %d успешно добавлен.\n", value)
}

func (s *MySet) Remove(value int) {
	if _, exists := s.data[value]; !exists {
		fmt.Printf("Элемент %d отсутствует во множестве. Удаление пропущено.\n", value)
		return
	}
	delete(s.data, value)
	fmt.Printf("Элемент %d успешно удалён.\n", value)
}

func (s *MySet) Contains(value int) bool {
	_, exists := s.data[value]
	return exists
}

func (s *MySet) LoadFromFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Ошибка: не удалось открыть файл %s\n", filename)
		return
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if val, err := strconv.Atoi(line); err == nil {
			s.data[val] = struct{}{}
		}
	}
}

func (s *MySet) SaveToFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Ошибка: не удалось открыть файл для записи %s\n", filename)
		return
	}
	defer file.Close()

	elems := s.GetElements()
	sort.Ints(elems)
	for _, x := range elems {
		fmt.Fprintln(file, x)
	}
}

func (s *MySet) GetElements() []int {
	elems := make([]int, 0, len(s.data))
	for x := range s.data {
		elems = append(elems, x)
	}
	return elems
}
