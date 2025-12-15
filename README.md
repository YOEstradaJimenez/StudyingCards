# Flashcard helper
This repository provides a flashcard-based learning algorithm that helps users practice and retain knowledge efficiently. The algorithm relies on a predefined text file format (e.g., quiz.txt), where correct answers are clearly marked with a tilde (~).

Text file format
The flashcard algorithm relies on a simple, structured text file format. Each quiz file (e.g., quiz.txt) must follow these rules:
- Question title: Each block begins with the question text.
- Answer options: The question is followed by one or more possible answers, each on a new line.
- Correct answers: Marked with a tilde ~ at the beginning of the line.
- Separation: Each question block ends with an empty line — including the last question in the file.
- Example:
Crowdfunding types include:
Interest-free basis
~Mutually beneficial basis
Based on crowdsourcing
~Debt-based
~Equity-based

## Features
- Parse quiz files with multiple-choice questions in a simple text format.
- Flashcard generation for active recall practice.
- Shuffle mode to randomize question order for varied study sessions.
- Sequential mode to follow questions in their original order.
- Range assignment to focus on specific subsets of questions.
- Score tracking to monitor correct answers and measure progress.