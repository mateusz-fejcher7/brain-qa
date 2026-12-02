# Brain Q&A

A small proof of concept: a local LLM inside a Qt/QML desktop app.

You pick a brain part from a list, type a question, and a small language model running on your own machine (through [Ollama](https://ollama.com)) answers it. The answer streams in as the model writes it. Nothing leaves your computer.

The model only knows what it gets from the `ai-data/` folder: a short set of rules and one Markdown file per brain part.

## Requirements

- Qt 6.8 or newer (Quick, QuickControls2, Network)
- CMake 3.21 or newer and a C++17 compiler
- [Ollama](https://ollama.com), running locally
- A model pulled into Ollama. The default is `llama3.2:1b`:

  ```sh
  ollama pull llama3.2:1b
  ```

## Build and run

```sh
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/<platform>
cmake --build build
```

Start Ollama (the desktop app, or `ollama serve`), then run the app:

- macOS: `open build/appBrainQA.app`
- Linux: `./build/appBrainQA`
- Windows: `build\appBrainQA.exe` (or the Debug/Release subfolder)

The first question can take a while, because Ollama loads the model into memory.

## Configuration

| Environment variable | Default | What it does |
|---|---|---|
| `BRAIN_AI_MODEL` | `llama3.2:1b` | Any model name you have pulled into Ollama |
| `BRAIN_AI_DATA` | `<source dir>/ai-data` | Folder with the knowledge files |

This is a prototype: the path to `ai-data/` is compiled in from the source tree. If you move the binary, set `BRAIN_AI_DATA`.

The app talks to Ollama at `http://localhost:11434/api/chat`. That URL is fixed in [`src/OllamaClient.cpp`](src/OllamaClient.cpp).

## How it works

```
QML UI  ──ask(part, question)──▶  OllamaClient (C++)  ──HTTP POST /api/chat──▶  Ollama
  ▲                                     │                                         │
  └────── transcript (property) ◀───────┴──────── streamed NDJSON chunks ◀────────┘
```

1. On start, `OllamaClient` lists every `ai-data/*.md` file. Each file is one brain part, and its first `# Title` line is the name shown in the list.
2. When you ask a question, it builds one request:
   - **system message:** `ai-data/context/01-assistant-rules.md` + the selected part's file
   - **earlier messages:** up to the last 6 questions and answers about this part
   - **user message:** your question
3. The request goes to Ollama with streaming on, temperature 0.3 and an 8192-token context window.
4. Ollama answers with one JSON object per line. Each chunk is appended to the `transcript` property, and the QML `TextArea` updates through its binding.
5. When the answer is complete, the question and answer join the chat history, so follow-up questions like "tell me more" work.

Picking another part or pressing **New chat** clears the history.

## Project layout

```
src/OllamaClient.{h,cpp}   C++ class exposed to QML: loads parts, sends requests, parses the stream
src/main.cpp               App entry point
qml/Main.qml               The UI: part list, question field, conversation area
ai-data/*.md               One knowledge file per brain part
ai-data/context/           Assistant rules (sent to the model) and reference notes (not sent)
```

## Limitations

- It's a 1B-parameter model, so expect wrong or made-up answers now and then.
- It often ignores the length and formatting rules, so answers run long and show raw `**markdown**`.
- Chat history is kept only for the last 6 exchanges and for one part at a time.
- Only the selected part's file goes into the prompt. Questions about other parts fall back on the model's own memory.
- The brain facts are general educational content, not medical advice.

## License

[MIT](LICENSE)
