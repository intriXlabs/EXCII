
---
# <center> - EXCII - </center>
<center> A cross-Langauge cross-Terminal Framework which targets to make ansii control a explainable, understandable, and workable without excessive mental load.  </center>

---
### Table of Contents

- What is EXCII?
- Why EXCII?
- Design Philosophy
- Features
- Documentation
- Roadmap
- License
---
## What is EXCII :
EXCII is a framework which targets to make ansii explainable with verbose and proper naming, proper division, trees and more.

---
## Why EXCII ?

Throughout the evolution of terminal emulators, one thing has remained constant: **ANSI escape sequences**.

From early VT-series terminals to modern terminal emulators such as GNOME Terminal, Windows Terminal, Kitty, Alacritty, and others, terminal control has always been built on the same primitive—escape sequences.

Over time, higher-level frameworks such as **ncurses** emerged to simplify terminal application development. Rather than replacing ANSI sequences, they abstract them while understanding terminal capabilities and compatibility.

However, most existing libraries focus on building terminal applications, not on providing a clear, explainable, and language-independent abstraction of ANSI control itself.

**EXCII** exists to fill that gap.

Its goal is to serve as a lightweight middle layer that organises ANSI escape sequences into logical, reusable components, making terminal control easier to understand, implement, and extend across programming languages.

---
## Design philosophy
many of questions are already got their answers on Q&A.md

so before talking about main design, let me put constraints with escape sequence:
- escape sequence get's triggered by codes, for example famous example is **\033** which also be called **<code>ESC[</code>** which means opening escape sequence window
- each **<code>ESC[</code>** work as single byte. means a single character in a way
- each instructions combines **<code>ESC[ </code>** and other codes such as **48;2** for 256 color pallete.
- but in **48;5** each digit is a single byte character in itself.

indirectly each instruction is a stream of mini codes. the philosophy design use is make them what they are - pre existing string and make methods which return string and later:
- each string == one mini instruction
- combined instructions == instruction set

one big instruction set is work as a command to display to do something. which keep it efficient. the biggest bottleneck is **Terminal memory bandwidth** because each code is using few bytes which scales so fast.

each function in EXCII does return this instruction as string for later instruction sets.

---

# excii's core values
excii shares dna with unix philosophy, which is to make each function do one thing and do it well. this is the core value of excii.
what excii does is to make each function do one thing and do it well, which is to return a string of ansi escape sequence. this is the core value of excii.
as a wrapper it behaves very well and introduce a well explainable and understandable interface to work with ansi escape sequence. this is the core value of excii.

---

# excii's future
for now escii is under developement and it is not yet stable. but the future of excii is to make it a cross language framework which can be used in any programming language and any terminal emulator (mostly). the future of excii is to make it a cross platform framework which can be used in any operating system and any terminal emulator. the future of excii is to make it a cross platform framework which can be used in any programming language and any terminal emulator. the future of excii is to make it a cross platform framework which can be used in any programming language and any terminal emulator.