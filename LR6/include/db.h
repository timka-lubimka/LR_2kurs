#pragma once
#include <libpq-fe.h>
#include <cstdint>
#include <string>
#include <vector>

using std::string;
using std::vector;
using Id = std::int64_t;

class Database {
public:
    explicit Database(const string& connection_string);
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
    PGresult* query(const string& sql, const vector<string>& params = {});
    void command(const string& sql);
private:
    PGconn* connection_;
};

string value(PGresult* result, int row, int column);
