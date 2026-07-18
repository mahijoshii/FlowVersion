# FlowVersion Design

## Problem

Small local automation often grows from scripts into brittle formats. FlowVersion demonstrates how to evolve a workflow format while keeping old workflows usable.

## Goals

- Execute simple local workflows reliably.
- Use Protocol Buffers for versioned schemas.
- Preserve backward compatibility through a canonical internal model.
- Keep the codebase understandable enough for review and extension.

## Non-goals

- Distributed execution.
- Cloud-hosted orchestration.
- External AI summarization.
- A general-purpose programming language.

## Architecture

Workflow loading follows this path:

```text
Workflow file -> Parse protobuf text format -> Validate -> Canonical model -> Execute
```

The engine depends on an `ActionRegistry`, not concrete actions. Each action implements `IAction` and receives immutable action configuration plus mutable execution context.

## Component Responsibilities

- `proto/`: stable wire schemas.
- `loader`: protobuf parsing and canonical conversion.
- `validator`: envelope and canonical workflow checks.
- `migration`: v1-to-v2 conversion.
- `engine`: ordered execution, timing, retries, and structured results.
- `src/actions`: local action implementations.
- `summarizer`: deterministic sentence scoring.

## Protobuf Design

The envelope stores `schema_version` and one payload. V2 keeps v1 field numbers for workflow identity and action kinds, then adds new fields. Removed field numbers must be reserved before removal in future versions.

## Canonical Model

The canonical model hides protobuf version differences from execution. V1 workflows receive defaults such as two summary sentences, overwrite writes, and zero retries.

## Migration Strategy

Migration copies v1 identity and actions into v2, adds a description, sets action display names to IDs, sets retries to zero, and explicitly records v2 defaults.

## Error Handling

Validation accumulates errors so users can fix multiple issues in one edit. Execution stops on the first failed action and returns action-level status, timing, attempts, and the last output path.

## Testing

Tests cover action behavior, summarization, validation, migration, retry behavior, and end-to-end execution with temporary directories. Tests are deterministic and avoid network calls.

## Feature Rollout

`FLOWVERSION_ENABLE_V2` allows v2 support to be compiled out while keeping v1 live. That lets teams deploy the newest engine to old workflows before enabling new schema features.

## Alternatives Considered

JSON was simpler to hand-edit, but Protocol Buffers better demonstrate schema evolution. A plugin system was avoided because an in-process registry is enough for this scope.

## Scalability and Security

The engine is intentionally local and sequential. File paths are validated for emptiness and invalid characters, and delay/retry bounds prevent accidental long-running workflows. Future hardening could add sandboxed path roots.

## Future Work

- Backoff policies for retries.
- JSON/YAML importers that convert into protobuf.
- More action types.
- Reserved field documentation for future schema removals.
