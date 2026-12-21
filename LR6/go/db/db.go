package db

/*
#cgo CFLAGS: -IC:/msys64/ucrt64/include
#cgo LDFLAGS: -LC:/msys64/ucrt64/lib -lpq
#include <stdlib.h>
#include <libpq-fe.h>
*/
import "C"

import (
	"context"
	"errors"
	"fmt"
	"strconv"
	"unsafe"
)

var ErrNoRows = errors.New("строка не найдена")

type DB struct{ conn *C.PGconn }
type Tx struct {
	db       *DB
	finished bool
}
type Rows struct {
	data  [][]string
	index int
}
type Row struct {
	values []string
	err    error
}

func Open(_ context.Context, url string) (*DB, error) {
	cURL := C.CString(url)
	defer C.free(unsafe.Pointer(cURL))
	conn := C.PQconnectdb(cURL)
	if C.PQstatus(conn) != C.CONNECTION_OK {
		err := C.GoString(C.PQerrorMessage(conn))
		C.PQfinish(conn)
		return nil, fmt.Errorf("ошибка подключения: %s", err)
	}
	encoding := C.CString("UTF8")
	defer C.free(unsafe.Pointer(encoding))
	C.PQsetClientEncoding(conn, encoding)
	return &DB{conn: conn}, nil
}
func (db *DB) Close() { C.PQfinish(db.conn) }

func (db *DB) run(sql string, args ...any) ([][]string, error) {
	cSQL := C.CString(sql)
	defer C.free(unsafe.Pointer(cSQL))
	params := make([]*C.char, len(args))
	for i, arg := range args {
		params[i] = C.CString(fmt.Sprint(arg))
		defer C.free(unsafe.Pointer(params[i]))
	}
	var values **C.char
	if len(params) > 0 {
		values = (**C.char)(unsafe.Pointer(&params[0]))
	}
	result := C.PQexecParams(db.conn, cSQL, C.int(len(params)), nil, values, nil, nil, 0)
	if result == nil {
		return nil, errors.New(C.GoString(C.PQerrorMessage(db.conn)))
	}
	defer C.PQclear(result)
	status := C.PQresultStatus(result)
	if status != C.PGRES_TUPLES_OK && status != C.PGRES_COMMAND_OK {
		return nil, errors.New(C.GoString(C.PQresultErrorMessage(result)))
	}
	data := make([][]string, int(C.PQntuples(result)))
	for i := range data {
		data[i] = make([]string, int(C.PQnfields(result)))
		for j := range data[i] {
			if C.PQgetisnull(result, C.int(i), C.int(j)) == 0 {
				data[i][j] = C.GoString(C.PQgetvalue(result, C.int(i), C.int(j)))
			}
		}
	}
	return data, nil
}
func (db *DB) QueryRowContext(_ context.Context, sql string, args ...any) *Row {
	data, err := db.run(sql, args...)
	if err != nil {
		return &Row{err: err}
	}
	if len(data) == 0 {
		return &Row{err: ErrNoRows}
	}
	return &Row{values: data[0]}
}
func (db *DB) QueryContext(_ context.Context, sql string, args ...any) (*Rows, error) {
	data, err := db.run(sql, args...)
	return &Rows{data: data}, err
}
func (db *DB) ExecContext(_ context.Context, sql string, args ...any) (int64, error) {
	_, err := db.run(sql, args...)
	return 0, err
}
func (db *DB) BeginTx(ctx context.Context, _ any) (*Tx, error) {
	_, err := db.ExecContext(ctx, "BEGIN")
	if err != nil {
		return nil, err
	}
	return &Tx{db: db}, nil
}
func (tx *Tx) QueryRowContext(ctx context.Context, sql string, args ...any) *Row {
	return tx.db.QueryRowContext(ctx, sql, args...)
}
func (tx *Tx) ExecContext(ctx context.Context, sql string, args ...any) (int64, error) {
	return tx.db.ExecContext(ctx, sql, args...)
}
func (tx *Tx) Commit() error {
	_, err := tx.db.ExecContext(context.Background(), "COMMIT")
	if err == nil {
		tx.finished = true
	}
	return err
}
func (tx *Tx) Rollback() error {
	if tx.finished {
		return nil
	}
	_, err := tx.db.ExecContext(context.Background(), "ROLLBACK")
	if err == nil {
		tx.finished = true
	}
	return err
}

func scan(values []string, targets ...any) error {
	if len(values) != len(targets) {
		return errors.New("неверное число столбцов")
	}
	for i, target := range targets {
		switch out := target.(type) {
		case *string:
			*out = values[i]
		case *int:
			value, err := strconv.Atoi(values[i])
			if err != nil {
				return err
			}
			*out = value
		case *int64:
			value, err := strconv.ParseInt(values[i], 10, 64)
			if err != nil {
				return err
			}
			*out = value
		case *bool:
			*out = values[i] == "t"
		default:
			return fmt.Errorf("неподдерживаемый тип: %T", target)
		}
	}
	return nil
}
func (row *Row) Scan(targets ...any) error {
	if row.err != nil {
		return row.err
	}
	return scan(row.values, targets...)
}
func (rows *Rows) Next() bool { return rows.index < len(rows.data) }
func (rows *Rows) Scan(targets ...any) error {
	if !rows.Next() {
		return ErrNoRows
	}
	err := scan(rows.data[rows.index], targets...)
	rows.index++
	return err
}
func (rows *Rows) Err() error   { return nil }
func (rows *Rows) Close() error { return nil }
