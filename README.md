# Student Information System

A C++17 terminal application for managing student records with PostgreSQL and libpqxx. Use synthetic student data for demonstrations.

Start with [installation](INSTALL.md), then follow the [manual](MANUAL.md). The [slides](docs/slides.html) open locally in a browser. See the [demo](docs/demo.md) and [review plan](docs/review.md).

## Follow one update through the code

1. Read src/main.cpp. The program reads whole lines so department names can contain spaces. The ID identifies the row and stays fixed.
2. Follow parse_id and validate in src/student.cpp. They reject incomplete integers, empty fields and common email errors before SQL runs.
3. Find Database::update in src/database.cpp. The SQL has five placeholders. libpqxx sends values separately so an apostrophe stays part of a name.
4. PostgreSQL enforces unique IDs and emails. A successful update commits and returns whether a row matched. An exception unwinds the stack and the transaction destructor rolls back uncommitted work.
5. Read tests/integration.cpp. It attempts to replace a department and email together using an existing email, then checks that the earlier department survived.

## Runtime

The app container runs an idle process between interactive sessions. Each docker exec opens a separate CLI process. The database is reachable by container name on an internal bridge with no host port. A named volume outlives the containers. Only one interactive session should be active during a restart because start replaces the app container.

This course prototype uses the database initialization role for the application. Restrict Docker access and use a separate least-privilege role before handling real records. No authentication, backup system or audit trail is included.
