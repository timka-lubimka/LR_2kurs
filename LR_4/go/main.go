package main

import (
	"bufio"
	"fmt"
	"os"
)

var input = bufio.NewReader(os.Stdin)

func main() {
	for {
		fmt.Print("\nLR4 / variant 19\n1. Race\n2. Employees\n3. Banker\n0. Exit\n> ")
		var choice int
		if _, err := fmt.Fscan(input, &choice); err != nil || choice == 0 {
			return
		}
		switch choice {
		case 1:
			runRace()
		case 2:
			runEmployees()
		case 3:
			runBanker()
		default:
			fmt.Println("Unknown option")
		}
	}
}
