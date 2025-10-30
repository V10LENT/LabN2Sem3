package main

import (
	"bufio"
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

// Task — структура операции
type Task struct {
	op       rune
	left     string
	right    string
	result   string
	depth    int
	pos      int
	priority int
}

func toBoolChar(c rune) bool {
	return c == '1'
}

func toCharBool(b bool) string {
	if b {
		return "1"
	}
	return "0"
}

func opPriority(op rune) int {
	switch op {
	case '!':
		return 3
	case '&':
		return 2
	case '|', '^':
		return 1
	default:
		return 0
	}
}

func applyOpChar(op rune, a, b bool) bool {
	switch op {
	case '!':
		return !a
	case '&':
		return a && b
	case '|':
		return a || b
	case '^':
		return a != b
	default:
		return false
	}
}

func tokenize(s string) []string {
	toks := make([]string, 0, len(s))
	for _, ch := range s {
		toks = append(toks, string(ch))
	}
	return toks
}

// parseCollect — рекурсивно собирает операции
func parseCollect(tokens []string, tasks *[]Task, tempCounter *int, depth int) string {
	// Скобки
	for i := 0; i < len(tokens); i++ {
		if tokens[i] == "(" {
			d := 1
			j := i + 1
			for ; j < len(tokens); j++ {
				if tokens[j] == "(" {
					d++
				} else if tokens[j] == ")" {
					d--
					if d == 0 {
						break
					}
				}
			}
			if j >= len(tokens) {
				fmt.Println("Ошибка: несбалансированные скобки")
				return "0"
			}
			inner := parseCollect(tokens[i+1:j], tasks, tempCounter, depth+1)
			tokens = append(tokens[:i], append([]string{inner}, tokens[j+1:]...)...)
			i = -1
			continue
		}
	}

	// Унарный !
	for i := 0; i < len(tokens); i++ {
		if tokens[i] == "!" {
			if i+1 >= len(tokens) {
				fmt.Println("Ошибка: нет операнда после '!'")
				continue
			}
			arg := tokens[i+1]
			*tempCounter++
			res := "t" + strconv.Itoa(*tempCounter)
			task := Task{'!', arg, "", res, depth, i, opPriority('!')}
			*tasks = append(*tasks, task)
			tokens = append(tokens[:i], append([]string{res}, tokens[i+2:]...)...)
			i = -1
		}
	}

	processBinary := func(opSet []rune) {
		for i := 1; i+1 < len(tokens); i++ {
			if len(tokens[i]) == 1 {
				op := rune(tokens[i][0])
				found := false
				for _, x := range opSet {
					if x == op {
						found = true
						break
					}
				}
				if found {
					left := tokens[i-1]
					right := tokens[i+1]
					*tempCounter++
					res := "t" + strconv.Itoa(*tempCounter)
					task := Task{op, left, right, res, depth, i, opPriority(op)}
					*tasks = append(*tasks, task)
					tokens = append(tokens[:i-1], append([]string{res}, tokens[i+2:]...)...)
					i = 0
				}
			}
		}
	}

	processBinary([]rune{'&'})
	processBinary([]rune{'|', '^'})

	if len(tokens) == 0 {
		return "0"
	}
	if len(tokens) != 1 {
		return strings.Join(tokens, "")
	}
	return tokens[0]
}

func main() {
	reader := bufio.NewReader(os.Stdin)
	fmt.Print("Введите логическое выражение без пробелов: ")
	expr, _ := reader.ReadString('\n')
	expr = strings.TrimSpace(expr)

	if expr == "" {
		fmt.Println("Пустое выражение")
		return
	}

	expr = strings.ReplaceAll(expr, " ", "")
	tokens := tokenize(expr)

	var tasks []Task
	tempCounter := 0
	rootToken := parseCollect(tokens, &tasks, &tempCounter, 1)

	if len(tasks) == 0 {
		res := "0"
		if len(rootToken) == 1 {
			res = rootToken
		}
		fmt.Println("\nРезультат (без задач):", res)
		return
	}

	maxDepth := 1
	for _, t := range tasks {
		if t.depth > maxDepth {
			maxDepth = t.depth
		}
	}

	stack := NewStack("Operations")

	for depth := 1; depth <= maxDepth; depth++ {
		for priority := 1; priority <= 3; priority++ {
			var group []Task
			for _, t := range tasks {
				if t.depth == depth && t.priority == priority {
					group = append(group, t)
				}
			}
			sort.Slice(group, func(i, j int) bool {
				return group[i].pos < group[j].pos
			})
			for i := len(group) - 1; i >= 0; i-- {
				t := group[i]
				s := fmt.Sprintf("%c:%s:%s:%s:%d:%d", t.op, t.left, t.right, t.result, t.depth, t.pos)
				stack.Push(s)
			}
		}
	}

	fmt.Println("\nСтек после записи всех операций (верх стека — первый в pop):")
	stack.Print()

	values := map[string]string{"0": "0", "1": "1"}

	fmt.Println("\nВыполнение операций (pop из стека, LIFO):")
	step := 0
	for !stack.IsEmpty() {
		task := stack.Read()
		stack.Pop()
		step++

		parts := strings.Split(task, ":")
		if len(parts) < 4 {
			fmt.Printf("Шаг %d: Непредвидимый формат задачи: %s\n", step, task)
			continue
		}
		op := rune(parts[0][0])
		left, right, res := parts[1], parts[2], parts[3]
		depth, pos := -1, -1
		if len(parts) > 4 {
			depth, _ = strconv.Atoi(parts[4])
		}
		if len(parts) > 5 {
			pos, _ = strconv.Atoi(parts[5])
		}

		vl := "0"
		if v, ok := values[left]; ok {
			vl = v
		} else if len(left) == 1 {
			vl = string(left[0])
		}
		vr := "0"
		if v, ok := values[right]; ok {
			vr = v
		} else if len(right) == 1 {
			vr = string(right[0])
		}

		a := toBoolChar(rune(vl[0]))
		b := toBoolChar(rune(vr[0]))
		r := applyOpChar(op, a, b)
		values[res] = toCharBool(r)

		if op == '!' {
			fmt.Printf("Шаг %d: !%s -> %s = %s (depth %d, pos %d)\n", step, left, res, values[res], depth, pos)
		} else {
			fmt.Printf("Шаг %d: %s %c %s -> %s = %s (depth %d, pos %d)\n",
				step, left, op, right, res, values[res], depth, pos)
		}
	}

	finalChar := "0"
	if v, ok := values[rootToken]; ok {
		finalChar = v
	} else if len(rootToken) == 1 {
		finalChar = string(rootToken[0])
	}
	fmt.Printf("\nОкончательный результат выражения: %s (токен %s)\n", finalChar, rootToken)
}
