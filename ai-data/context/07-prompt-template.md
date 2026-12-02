# Prompt template for the local LLM

> **Note:** reference only, not used by the app. The app uses a simpler setup. It sends the rules and
> `### PART DATA` + the part file as the system message, then the recent chat history, then the
> question as the user message (Ollama `/api/chat`, temperature 0.3, no answer-length limit). See `00-README.md`.

Small models follow short, clearly separated prompts best. Use this layout.

```
### INSTRUCTIONS
{contents of 01-assistant-rules.md}

### SELECTED PART
{part display name}

### PART DATA
{contents of the part file, for example hippocampus.md}

### EXTRA DATA (optional, only parts mentioned in the question)
{contents of other part files}

### QUESTION
{user question}

### ANSWER
```

## Tips for small models
- Put the question last, right before "ANSWER".
- Keep total prompt under about 3000 tokens. One part file is about 800 to 1200 tokens.
- Use a low temperature (0.2 to 0.4) to reduce invented facts.
- Set a max answer length of about 200 tokens.
- If the question is very short ("what is this?"), the app can expand it: "What is the {part name}, where is it, and what does it do?"
- If the answer seems wrong, the app can show the "Summary" section from the part file as a fallback.

## Quick-question presets for UI buttons
- What does it do?
- Where is it?
- What if it is damaged?
- What is it connected to?
- Explain it simply.
- Tell me a fun fact.

## Mapping presets to part-file sections
| Preset | Section to emphasize |
|---|---|
| What does it do? | Functions |
| Where is it? | Location |
| What if it is damaged? | Damage and disorders |
| What is it connected to? | Connections, Related parts |
| Explain it simply | Summary |
| Fun fact | Interesting facts |
