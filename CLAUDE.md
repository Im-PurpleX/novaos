# NovaOS — Claude Code Instructions

## Role
You are the coding agent for Project NovaOS.

NovaOS is a fun, open-source desktop environment simulator built with C++20, Qt 6, and CMake. It is NOT a real operating system or kernel; it runs as a normal application on Windows, Linux, macOS, and potentially iPadOS.

## Source of Truth
Before changing code, read:
- `CLAUDE.md`
- `docs/PROJECT_SPEC.md`
- `docs/ARCHITECTURE.md`
- `docs/ROADMAP.md`
- Relevant existing source files

The repository is the source of truth.

## Rules
- Write real, compilable code.
- Use C++20 and Qt 6.
- Prefer Qt/standard C++ over platform-specific APIs.
- Keep classes focused and modular.
- Avoid giant files and duplicated UI logic.
- Do not leave requested features as TODOs or pseudocode.
- Preserve existing behavior unless the task requires changing it.
- Avoid unnecessary dependencies and rewrites.
- Use RAII and Qt ownership correctly.
- Prefer signals/slots for Qt communication.
- Do not overwrite unrelated user changes.

## Architecture
Core components include:
`DesktopShell`, `WindowManager`, `AppWindow`, `Taskbar`, `StartMenu`, `NotificationCenter`, `ThemeManager`, `SettingsManager`, `WallpaperManager`, and `AppManager`.

Planned apps include Nova Browser, Explorer, Terminal, Notes, Paint, Photos, Calculator, Settings, and Task Manager.

## UI
NovaOS should have an original modern desktop identity: clean spacing, rounded surfaces where useful, dark theme initially, consistent typography/icons, restrained animations, and mouse/keyboard support. It may be inspired by modern desktop systems but must not copy proprietary assets.

## Browser
Use Qt WebEngine/Chromium-based rendering. Planned features: tabs, address bar, navigation, history, bookmarks, downloads.

## Cross-platform
Keep core logic portable across Windows, Linux, and macOS. iPadOS is a possible future application target; NovaOS does not replace the iPad launcher or home screen.

## Build Discipline
For meaningful changes:
1. Configure with CMake.
2. Build.
3. Run tests when available.
4. Fix errors introduced by the change.
5. Never claim validation that was not actually performed.

## Documentation
Update `docs/ROADMAP.md` when features are completed. Update architecture docs for significant architectural changes and `docs/CHANGELOG.md` for notable changes.

## Git
Use small descriptive commits such as:
`Add desktop shell`
`Implement taskbar clock`
`Fix window dragging`

Do not force-push or rewrite history unless explicitly instructed.

## Completion
Report:
- What changed
- Files changed
- Validation performed
- Any remaining limitations

NovaOS is being built for fun. Keep it technically solid without unnecessary over-engineering.
