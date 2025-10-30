package main

import (
	"fmt"
)

// Node — структура узла дерева
type Node struct {
	Data  int
	Left  *Node
	Right *Node
}

// Tree — структура бинарного дерева
type Tree struct {
	Root *Node
}

// AddRoot — создание корня дерева
func (t *Tree) AddRoot(value int) {
	if t.Root != nil {
		fmt.Println("Корень уже существует.")
		return
	}
	t.Root = &Node{Data: value}
	fmt.Println("Корень успешно создан:", value)
}

// Find — поиск узла по значению
func (t *Tree) Find(node *Node, value int) *Node {
	if node == nil {
		return nil
	}
	if node.Data == value {
		return node
	}
	if res := t.Find(node.Left, value); res != nil {
		return res
	}
	return t.Find(node.Right, value)
}

// AddTwoLeaves — добавление двух дочерних узлов к существующему
func (t *Tree) AddTwoLeaves(parentVal, leftVal, rightVal int) {
	parent := t.Find(t.Root, parentVal)
	if parent == nil {
		fmt.Println("Узел с таким значением не найден.")
		return
	}
	if parent.Left != nil || parent.Right != nil {
		fmt.Println("Узел уже имеет потомков.")
		return
	}
	if leftVal >= parentVal || rightVal <= parentVal {
		fmt.Println("Ошибка: левый < родителя, правый > родителя.")
		return
	}
	parent.Left = &Node{Data: leftVal}
	parent.Right = &Node{Data: rightVal}
	fmt.Printf("Добавлены листья: %d (левый), %d (правый) к узлу %d\n", leftVal, rightVal, parentVal)
}

// InorderTraversal — обход дерева в глубину (центрированный)
func (t *Tree) InorderTraversal(node *Node) {
	if node == nil {
		return
	}
	t.InorderTraversal(node.Left)
	fmt.Printf("%d ", node.Data)
	t.InorderTraversal(node.Right)
}
