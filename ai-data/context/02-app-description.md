# App description

## Name
Brain Q&A.

## What it is
A small Qt/QML desktop application where you ask a local language model about parts of the human brain.

## What the user can do
- Pick a brain part from a list.
- Type a question about the selected part, then ask follow-up questions.
- Read the reply from a local language model as it is written.
- Stop an answer early.
- Start a new chat.

## How the AI works
- The AI is a small local language model. It does not use the internet.
- With each question it receives the rules and the data file of the selected part.
- It also sees the last few questions and answers about the same part, so the user can ask follow-up questions.
- Its knowledge is limited to these files plus general language ability.

## Example questions users can ask
- What does this part do?
- Where is it located?
- What happens if it is damaged?
- Which parts is it connected to?
- Explain it like I am 10 years old.
- What is an interesting fact about it?

## Limits
- The app is educational, not clinical.
