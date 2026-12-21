package main

import (
	"context"
	"fmt"
	"os"

	"lr6go/db"
	"lr6go/ui"
)

func main() {
	url := os.Getenv("DATABASE_URL")
	if url == "" {
		fmt.Fprintln(os.Stderr, "Укажите DATABASE_URL для подключения к PostgreSQL")
		os.Exit(1)
	}
	connection, err := db.Open(context.Background(), url)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	defer connection.Close()
	ui.Run(connection)
}
