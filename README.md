# FlowVersion

FlowVersion is a C++20 command-line workflow automation engine. It reads a versioned Protocol Buffer workflow, validates it, converts it into one canonical internal model, and executes local actions in order.

The main example reads a text file, creates a deterministic extractive summary, and writes the result to another file. No cloud services, API keys, or external AI models are required.

## Features

- C++20 workflow engine with RAII and clear ownership.
- Versioned Protocol Buffer schemas with an envelope.
- Backward-compatible v1 execution on the newest engine.
- v1-to-v2 migration command.
- Action registry for adding actions without rewriting the engine.
- Validation that reports multiple errors at once.
- `FLOWVERSION_ENABLE_V2` feature flag for staged rollout.
- GoogleTest unit, integration, and compatibility tests.

## Architecture

```mermaid
flowchart LR
  A["Workflow textproto"] --> B["Versioned protobuf envelope"]
  B --> C["Validation"]
  C --> D["Canonical workflow model"]
  D --> E["Workflow engine"]
  E --> F["Action registry"]
  F --> G["ReadFile"]
  F --> H["SummarizeText"]
  F --> I["WriteFile"]
  F --> J["Delay"]
```

## Build

Windows PowerShell:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DFLOWVERSION_ENABLE_V2=ON
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Linux:

```bash
sudo apt-get install -y cmake g++ protobuf-compiler libprotobuf-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DFLOWVERSION_ENABLE_V2=ON
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

## CLI

```powershell
.\build\Release\flowversion.exe validate examples\summarize_v1.textproto
.\build\Release\flowversion.exe run examples\summarize_v1.textproto
.\build\Release\flowversion.exe migrate examples\summarize_v1.textproto --output migrated_v2.textproto
.\build\Release\flowversion.exe list-actions
```

Disable v2 at configure time:

```powershell
cmake -S . -B build-v1 -DFLOWVERSION_ENABLE_V2=OFF
```

When disabled, v1 workflows still run and v2 workflows return a clear validation error. This supports staged rollout: ship readers for old workflows first, then enable the new schema when operators are ready.

## Compatibility

Schema v1 supports workflow ID, name, ordered actions, `ReadFile`, `SummarizeText`, `WriteFile`, and `Delay`. Schema v2 preserves existing field numbers and adds description, metadata, action display names, retry count, configurable summary sentence count, and write modes.

Known limitations: workflow files are local textproto files, the summarizer is extractive rather than semantic, and retry behavior is immediate without backoff.
