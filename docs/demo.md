# Five-minute demonstration

Use a disposable database with unused IDs. Open slides.html and advance with Page Down.

1. Show the build and CTest output. Explain any skipped test. Run scripts/start.sh twice and scripts/status.sh. If Docker is unavailable, show the source and clearly identify the demo as a walkthrough.
2. Run docker exec -it sis-app sis. Enter add, then 42, Ana, O'Neil, CS and ana@example.org on separate lines. Run list. Explain why the apostrophe works.
3. Add 43, Ali, Smith, Math, ali@example.org. Update 42 with Ana, O'Neil, Physics and ali@example.org. Show the warning and list. CS should remain. Repeat with ana@example.org to commit Physics.
4. Quit, run scripts/stop.sh then scripts/start.sh, reopen the CLI and list. Point out the retained department.
5. Delete 42, cancel once, then confirm with yes. Remove 43 too. List, quit and stop.

## Instructor questions

**What is RAII?** A C++ object ties resource cleanup to its lifetime. Leaving the scope destroys the transaction even when an exception is thrown.

**Why check data twice?** The CLI gives immediate feedback. PostgreSQL enforces uniqueness even when two processes write concurrently.

**What does pg_isready prove?** The server accepts connections. The separate CLI startup check tests authentication and schema access.

**Is start idempotent?** The intended result is one database and one app using the same data. The app is replaced so existing sessions end. Verify this with CI before claiming it works.

**What happens if the connection drops during commit?** The client may be uncertain whether the write succeeded. Reconnect and check the ID before retrying.

**Why use a bridge and a volume?** The bridge provides private communication. The volume separates persistent storage from container lifetime.
