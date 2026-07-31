
# exciimd showcase

A compact markdown file designed to demonstrate the full terminal preview surface of exciimd.

---

## Headings

# Level 1 heading
## Level 2 heading
### Level 3 heading
#### Level 4 heading
##### Level 5 heading
###### Level 6 heading

---

## Inline formatting

This line shows **bold**, _italic_, __underline__, ~~strikethrough~~, and `inline code`.

You can also combine styles like **bold and _italic_ together** or use escaped markers like \*not italic\*.

---

## Links

The renderer shows links in a distinct style, for example [EXCII repository](https://example.com/excii).

---

## Lists

- Bullet item one
- Bullet item two with **bold** text
  - Nested bullet item
  - Another nested bullet item

1. Ordered item one
2. Ordered item two
3. Ordered item three

---

## Task items

- [x] Completed task
- [ ] Open task
- [x] Another finished task with _style_

---

## Blockquotes

> A simple quote line.
> A second quote line to show multi-line quote rendering.

>> A nested quote line.

---

## Code fence

```cpp
#include <iostream>

int main() {
    std::cout << "Hello from exciimd" << std::endl;
    return 0;
}
```

---

## Table

| Feature | Example | Notes |
|---------|---------|-------|
| Heading | `# Title` | Uses the heading renderer |
| Inline code | `` `value` `` | Rendered as a highlighted token |
| Bold | `**text**` | Styled inline |
| List | `- item` | Bullets and ordered items are supported |

---

## Horizontal rule

The line below is a markdown rule.

---

## Wrapping

This paragraph is intentionally long so that exciimd has to wrap it to the terminal width and keep the preview readable on narrower terminals without breaking the layout or losing the content.

---

## Notes

This file is meant to be rendered with exciimd by calling the single entry point on a markdown path.

It exercises the parser paths for headings, emphasis, links, lists, task items, quotes, code fences, tables, rules, and wrapping in one document.