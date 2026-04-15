# CONTRIBUTING

## Project Scope
This project implements a Gomoku (15x15) game using C++17 and SFML.

## Architecture Standards
- Use a modern, modular software architecture.
- Keep game rules and rendering logic separated.
- Prefer low coupling and high cohesion between components.
- Organize responsibilities by layer (e.g., domain/game logic, application flow, presentation/UI, infrastructure).

## Coding Standards
- Prioritize readability and maintainability.
- Write clear class and function names that reflect responsibilities.
- Avoid monolithic functions; keep functions focused and short.
- Minimize global mutable state.
- Use C++17 features where they improve clarity and safety.

## Quality Requirements
- Core game rules must be deterministic and testable.
- Validate illegal moves and provide explicit feedback.
- Ensure features are implemented in a way that supports future extension (AI, replay, save/load, network).

## UI/UX Requirements
- Board state, current player, and operation hints must be clearly visible.
- User interactions should be responsive and provide immediate visual feedback.
- End-of-game and invalid-action feedback must be explicit.

## Delivery Expectation
- Follow this document as the baseline for implementation and future contributions.