package main

import (
	"bufio"
	"fmt"
	"os"
)

func main() {
	tree := &Tree{}
	scanner := bufio.NewScanner(os.Stdin)

	for {
		fmt.Println("\nМеню:")
		fmt.Println("1 — Создать дерево (задать корень)")
		fmt.Println("2 — Добавить два листа к узлу")
		fmt.Println("3 — Показать обход Inorder (центрированный)")
		fmt.Println("4 — Сохранить дерево в файл")
		fmt.Println("5 — Загрузить дерево из файла")
		fmt.Println("0 — Выход")
		fmt.Print("Выберите действие: ")

		scanner.Scan()
		choice := scanner.Text()

		switch choice {
		case "1":
			var rootVal int
			fmt.Print("Введите значение корня: ")
			fmt.Scan(&rootVal)
			tree.AddRoot(rootVal)

		case "2":
			var parent, left, right int
			fmt.Print("Введите значение родителя: ")
			fmt.Scan(&parent)
			fmt.Print("Введите значение левого потомка: ")
			fmt.Scan(&left)
			fmt.Print("Введите значение правого потомка: ")
			fmt.Scan(&right)
			tree.AddTwoLeaves(parent, left, right)

		case "3":
			fmt.Println("Inorder обход дерева:")
			tree.InorderTraversal(tree.Root)
			fmt.Println()

		case "4":
			tree.SaveToFile("tree.txt")

		case "5":
			tree.LoadFromFile("tree.txt")

		case "0":
			fmt.Println("Завершение работы.")
			return

		default:
			fmt.Println("Некорректный выбор, попробуйте снова.")
		}
	}
}
