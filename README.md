# Quote Generator

A menu-driven random quote generator developed using C and MySQL.

## About the Project

The program allows users to choose from five categories of quotes: Love, Motivation, Life, Technology and Funny.

Based on the selected category, the program accesses the corresponding MySQL table and randomly selects a quote along with its author's name. The selected quote is then displayed to the user.

## Technologies Used

- C Programming
- MySQL

## How It Works

1. The program connects to the MySQL database.
2. A menu displays the available quote categories.
3. The user selects a category.
4. The program accesses the corresponding table.
5. A random quote and its author are retrieved and displayed.
6. The user can choose whether to generate another quote.

## Database Structure

The database contains five tables:
- love
- motivation
- life
- technology
- funny

Each table stores quotes and their authors.

## Project Files

- `Quote.c` – Main C program.
- `quote_generator.sql` – Database and table creation with sample quotes.

## Author

Swanandi Rothe
