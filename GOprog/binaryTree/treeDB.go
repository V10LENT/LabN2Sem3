package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

// SaveToFile — сохраняет дерево в файл (inorder-последовательность)
func (t *Tree) SaveToFile(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка при создании файла:", err)
		return
	}
	defer file.Close()

	var writeInorder func(*Node)
	writeInorder = func(n *Node) {
		if n == nil {
			return
		}
		writeInorder(n.Left)
		fmt.Fprintln(file, n.Data)
		writeInorder(n.Right)
	}
	writeInorder(t.Root)

	fmt.Println("Дерево успешно сохранено в", filename)
}

// LoadFromFile — загружает дерево (создает сбалансированное дерево из отсортированных значений)
func (t *Tree) LoadFromFile(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка при чтении файла:", err)
		return
	}
	defer file.Close()

	var values []int
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		val, err := strconv.Atoi(strings.TrimSpace(scanner.Text()))
		if err == nil {
			values = append(values, val)
		}
	}

	// рекурсивная сборка сбалансированного дерева
	var build func([]int) *Node
	build = func(arr []int) *Node {
		if len(arr) == 0 {
			return nil
		}
		mid := len(arr) / 2
		return &Node{
			Data:  arr[mid],
			Left:  build(arr[:mid]),
			Right: build(arr[mid+1:]),
		}
	}

	t.Root = build(values)
	fmt.Println("Дерево загружено из", filename)
}
