# ai-data: how this data is organized

This folder is the knowledge base for the Brain Q&A assistant.

## Layout
- `<part-id>.md` (in this folder's root) : one file per brain part. Example: `hippocampus.md`.
- `context/01-assistant-rules.md` : rules for the model. Sent with every question.
- `context/02-app-description.md` : what the app does.
- `context/03-brain-overview.md` : general brain facts.
- `context/04-glossary.md` : short definitions of terms.
- `context/05-directions-and-planes.md` : anatomical direction words.
- `context/06-part-index.md` : list of all parts, their file names and other names.
- `context/07-prompt-template.md` : a more structured prompt layout and tips for small models.

## What the app sends to the model
1. The app lists every `*.md` file in this folder's root. Each one is a part; the first `# Title` line is its display name.
2. The user picks a part from the list and types a question.
3. The app sends one chat request to Ollama:
   - system message: `context/01-assistant-rules.md` + `### PART DATA` + `<part-id>.md`
   - earlier messages: up to the last 6 questions and answers about the same part
   - user message: the question
4. Picking another part, or pressing "New chat", starts a new conversation.

Only `01-assistant-rules.md` and the part files reach the model. The other `context/` files are reference notes. They are not sent to the model.

## Part file format (all part files use the same headings)
Id, Names, Summary, Location, Structure, Functions, Connections, Neurotransmitters and blood supply, Damage and disorders, Interesting facts, Related parts, Q&A.

## Notes
- Files are plain Markdown, UTF-8, English.
- Facts are general educational anatomy. They are not medical advice.
- Typical part file size: 70 to 85 lines. Small enough for a small context window.
