# Review and release plan

These are local notes. GitHub activity is pending.

## Local self-review

| Area | Evidence | Remaining check |
|---|---|---|
| Input | 13 CTest cases passed | Try multilingual names in a live session |
| Shutdown | Reproduced a double free in a minimal libpqxx program and verified exit 1 after linking with pqxx.map | Retest on the container package |
| SQL | Reviewed bound parameters, commit scopes and duplicate-email assertion | Run postgres_crud with a server |
| Shell | ShellCheck passed and reset and push refused missing flags | Verify repeated startup with Docker access |
| Secrets | Docker context allowlist excludes .env and Git ignores it | Review the diff before publication |

## Branch order

The initial ignore-only commit anchors main and develop. Review feature/foundation, feature/database, feature/cli, feature/tests, feature/containers, feature/ci and feature/docs in that order. Each depends on the previous branch. Open each PR into develop after its predecessor merges, preserving commit history. Use a release PR from develop to main. Compare existing remote history before any push.

For each PR record the actual result.

- [ ] Link the issue and describe the change in your own words.
- [ ] Inspect the diff, including ignored file handling and logs.
- [ ] Record commands, observed results and unresolved failures.
- [ ] Verify CI and resolve review findings before merging.

## Proposed follow-up issues

1. Verify Ubuntu image dependencies on a Docker runner.
2. Confirm duplicate-email rollback on PostgreSQL.
3. Verify second startup and persistence across shutdown.
4. Exercise reset on a disposable volume.
5. Test interactive error recovery with multilingual input.
6. Restrict application database privileges.
7. Rehearse backup and restore before a database upgrade.
8. Validate release artifacts and demo steps on a clean machine.

Create board cards for actual issues and move them between backlog, in progress, review and done only as work changes. Document setup, validation, schema, transactions, CLI, network, storage, tests, troubleshooting and release in the Wiki as each topic is verified. Track real edits and reviews without backdating.

## Candidate v1.0

Scope includes CRUD, validation, transaction handling, Docker lifecycle scripts and CI. Release remains blocked until live tests and CI pass. After approval, build from the reviewed main commit, check both image tags identify that build, publish to ramezakkila/sis-project-app, and create the GitHub v1.0 tag and release with test evidence. Never include local settings.
