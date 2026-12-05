### Keywords: uppercase (SELECT, FROM, WHERE, AND, ORDER BY).
### Field names: lowercase (author, year, rating).
### String values: double-quoted.
### Numeric values: unquoted.
### Commands: end with a semicolon.
### Case sensitivity: keywords are case-insensitive internally, even if you prefer typing them uppercase(SQL-like).

To select a exact from all tables using the author index
SELECT * FROM books WHERE author = "Richard Feynman";
Breakdown:
SELECT *	Return all fields
FROM books	Search the books dataset
WHERE	Apply a condition
author	Field to search
=	Exact match
"Richard Feynman"	Search value

SELECT * FROM books
WHERE rating >= 7.5 AND rating <= 9.0
ORDER BY rating ASC;