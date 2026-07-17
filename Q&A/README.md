
## 1. Why is every function prefixed with `trigger`?

During the design of EXCII, I wanted it to be a **mid-level abstraction**. Every function represents an instruction that can be freely combined with other instructions.

The word `trigger` was chosen because each function simply triggers a specific terminal behavior by generating the corresponding ANSI instruction. EXCII itself does not perform terminal I/O—it only creates instructions.

---

## 2. Why does every API return `std::string` instead of writing directly to `std::cout`?

Every generated string represents an ANSI instruction.

Since every instruction is a `std::string`, multiple instructions can be combined naturally using string concatenation before being written to the terminal.

This design makes buffering, pipelining, logging, and custom rendering straightforward.

---

## 3. What does "Mid-Level Abstraction" mean in EXCII?

Mid-level abstraction means that EXCII stays between raw ANSI escape sequences and complete terminal UI frameworks.

Its design follows a few simple principles:

* Every method performs a single task.
* Methods can be freely combined.
* Complex instruction pipelines can be built.
* Higher-level systems can be implemented on top of EXCII.

EXCII provides building blocks rather than complete UI components.

---

## 4. Why should I use EXCII instead of writing raw ANSI escape sequences?

If writing raw ANSI escape sequences works well for your project, there is no requirement to use EXCII.

EXCII exists to make ANSI programming:

* more understandable
* more explainable
* easier to maintain
* easier to read

Instead of remembering numeric escape codes, developers work with descriptive APIs.

---

## 5. Why are function names intentionally verbose?

The naming prioritizes readability over brevity.

Every function is designed to be self-explanatory so that code remains understandable even months later.

Longer names also make APIs easier to discover through IDE auto-completion.

---

## 6. Why doesn't EXCII provide widgets, buttons, windows, or a complete TUI framework?

Because that is outside the scope of EXCII.

EXCII is designed to generate ANSI instructions—not to become a complete TUI framework.

However, it is intended to serve as a foundation for anyone who wants to build a terminal UI framework on top of it.

---

## 7. Which terminals are officially supported?

EXCII mainly depends on the C++ Standard Library and ANSI escape sequences.

Any modern terminal that supports ANSI escape sequences should work correctly.

Terminal compatibility ultimately depends on the terminal's ANSI support rather than EXCII itself.

---

## 8. Why does EXCII generate instructions instead of maintaining an internal terminal state?

Maintaining an internal terminal state would move EXCII toward becoming a high-level framework.

The goal of EXCII is to remain a stateless mid-level abstraction.

This keeps the library predictable, lightweight, and easy to integrate into different architectures.

---

## 9. Why isn't EXCII built on top of ncurses?

EXCII follows a different design philosophy.

Libraries such as ncurses provide higher-level compatibility layers and terminal management.

EXCII instead works directly with ANSI escape sequences to expose a composable mid-level abstraction while keeping the generated output transparent.

---

## 10. Can I combine multiple trigger functions into a single pipeline before writing to the terminal?

Yes. That is one of the primary design goals.

```cpp
std::string buffer =
    triggerScreenEraseAll()
    + triggerCursorHome()
    + triggerTrgbFgColor(255, 0, 0)
    + "Hello, EXCII!";

std::cout << buffer;
```

You are free to build pipelines, buffers, renderers, or any custom workflow by combining trigger functions before sending the final result to the terminal.

---
