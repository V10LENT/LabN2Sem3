package main

import (
	"fmt"
	"os"
	"strconv"
)

func main() {
	if len(os.Args) < 5 {
		fmt.Fprintln(os.Stderr, "Использование: ./program --file <путь> --query <операция>")
		fmt.Fprintln(os.Stderr, "Примеры операций:\n insert <число>\n remove <число>\n contains <число>")
		return
	}

	fileFlag := os.Args[1]
	filename := os.Args[2]
	queryFlag := os.Args[3]
	query := os.Args[4]

	if fileFlag != "--file" || queryFlag != "--query" {
		fmt.Fprintln(os.Stderr, "Ошибка: неверные параметры.")
		return
	}

	set := NewMySet()
	set.LoadFromFile(filename)

	switch query {
	case "insert":
		if len(os.Args) < 6 {
			fmt.Fprintln(os.Stderr, "Укажите число для вставки.")
			return
		}
		val, _ := strconv.Atoi(os.Args[5])
		set.Insert(val)
		set.SaveToFile(filename)
	case "remove":
		if len(os.Args) < 6 {
			fmt.Fprintln(os.Stderr, "Укажите число для удаления.")
			return
		}
		val, _ := strconv.Atoi(os.Args[5])
		set.Remove(val)
		set.SaveToFile(filename)
	case "contains":
		if len(os.Args) < 6 {
			fmt.Fprintln(os.Stderr, "Укажите число для проверки.")
			return
		}
		val, _ := strconv.Atoi(os.Args[5])
		if set.Contains(val) {
			fmt.Println("Элемент присутствует в множестве.")
		} else {
			fmt.Println("Элемент отсутствует в множестве.")
		}
	default:
		fmt.Fprintf(os.Stderr, "Неизвестная операция: %s\n", query)
	}
}
