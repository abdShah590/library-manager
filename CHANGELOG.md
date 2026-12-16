# Changelog

## v1.2.1 - 2026-12-16

- Reject numeric prefixes such as `17abc` or `2.5` instead of accepting a different ID or command.
- Keep surrounding whitespace valid and test both cases.

## v1.2.0 - 2026-12-16

- Issue an available book and accept its return. Reject repeated transactions.
- Keep search on 3 and assign issue and return to 4 and 5.

## v1.1.0 - 2026-12-16

- Search by ID and report missing books without changing the catalogue.

## v1.0.0 - 2026-12-16

- Add books with unique positive IDs, titles and authors.
- Display each book and its availability, including an empty-catalogue message.
