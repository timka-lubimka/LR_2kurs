#include "db.h"
#include <stdexcept>

using namespace std;
Database::Database(const string& connection_string) {
    connection_ = PQconnectdb(connection_string.c_str());
    if (PQstatus(connection_) != CONNECTION_OK) {
        string error = PQerrorMessage(connection_);
        PQfinish(connection_);
        throw runtime_error("Ошибка подключения: " + error);
    }
    PQsetClientEncoding(connection_, "UTF8");
}

Database::~Database() { PQfinish(connection_); }

PGresult* Database::query(const string& sql, const vector<string>& params) {
    vector<const char*> values;
    for (const auto& param : params) values.push_back(param.c_str());
    PGresult* result = PQexecParams(connection_, sql.c_str(), static_cast<int>(values.size()),
                                    nullptr, values.data(), nullptr, nullptr, 0);
    ExecStatusType status = PQresultStatus(result);
    if (status != PGRES_TUPLES_OK && status != PGRES_COMMAND_OK) {
        string error = PQresultErrorMessage(result);
        PQclear(result);
        throw runtime_error("Ошибка SQL: " + error);
    }
    return result;
}

void Database::command(const string& sql) {
    PGresult* result = query(sql);
    PQclear(result);
}

string value(PGresult* result, int row, int column) {
    return PQgetisnull(result, row, column) ? "-" : PQgetvalue(result, row, column);
}
