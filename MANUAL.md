# Operator manual

Run scripts/start.sh, then docker exec -it sis-app sis. Enter one lowercase command at the prompt.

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
