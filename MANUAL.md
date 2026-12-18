# Operator manual

Run `./scripts/start.sh` from the project root after changing source code. This rebuilds the image and replaces the app container while keeping the database.

## One command per invocation

Use an unused ID and email for this example. The final command immediately deletes the example record.

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@example.com
./sis list
./sis update --id 1001 --dept "Computer Science"
./sis list
./sis delete --id 1001
```

The launcher forwards arguments to `docker exec sis-app sis`. For example, `docker exec sis-app sis list` and `./sis list` are equivalent. Use `./sis --help` for syntax.

Supply each option once in any order. Quote values containing spaces. Both --dept and --department refer to the same field. Add requires all five fields. Update requires an ID and at least one changed field. Omitted fields retain their values. Delete requires only an ID and skips confirmation. Results go to stdout and logs to stderr. The command returns 0 on success, 2 for invalid arguments and 1 for a missing record or database failure. Docker may return its own errors.

## Interactive menu

Run `./sis` without arguments. Enter one lowercase command at the prompt.

| Command | Result |
|---|---|
| add | Enter ID, name, surname, department and email on separate lines. |
| list | Display all five fields in ascending ID order. |
| update | Enter the existing ID and all four replacement values. |
| delete | Enter the ID and confirm with yes. Other answers cancel. |
| quit | Close this session. |

IDs range from 1 to 2147483647. Text fields accept 1–100 bytes and reject blank input and ASCII controls. Email checks cover basic address structure only. Duplicate emails are case sensitive. After an error, use list to verify the stored data.

The CLI logs events to standard error. To retain a log during a scripted run use docker exec -i sis-app sis < commands.txt 2>>sis.log. Protect input and output files containing personal information.

## Lifecycle

- scripts/status.sh lists project resources and checks database readiness.
- scripts/stop.sh removes the two containers and network. Student data stays in sis-data.
- scripts/start.sh rebuilds the image, reuses the database and recreates the app. Close open sessions first.
- scripts/reset.sh --delete-data permanently removes the project volume after stopping. Use only with disposable data or a verified backup.
- scripts/push.sh requires an explicit publication flag. Reserve this for an approved release after Docker login and successful verification.
