# gcore Spec

## Purpose

`gcore` is the small shared base for the g-libraries. It exists to avoid
copying the same tiny id, hash, handle, diagnostic, and math helpers across many
repos.

The bar for adding code here is intentionally high: at least two libraries
should need the same concrete type or function.

## Responsibilities

1. Stable hash helpers.
2. Generation handles.
3. Small fixed-responsibility handle pool.
4. Tiny diagnostic records.
5. Tiny vector and rectangle types.

## Not Responsible

1. No engine framework.
2. No generic utility junk drawer.
3. No filesystem policy.
4. No logging framework.
5. No SDL, ImGui, Lua, renderer, or audio dependency.
6. No app lifecycle.
7. No global registry.

## Diagnostics

Diagnostics are passive records returned to callers. A caller decides whether to
print them, show them in a tool, store them, or fail a load.

Fields:

1. Severity.
2. Stable code.
3. Message.
4. Optional source location.
5. Optional related key/id string.

## Handles

Handles contain an id and generation. Pools invalidate stale handles by bumping
the slot generation when a slot is reused.

The pool is intentionally small. It does not provide iteration policy, event
hooks, thread safety, or custom allocation.

## Hashing

Hashing uses 64-bit FNV-1a. It is stable and simple, not cryptographic.
