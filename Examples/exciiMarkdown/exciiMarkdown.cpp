#include "../../Include/EXCII.cpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <sys/ioctl.h>
#include <unistd.h>

class exciiMarkdown {
private:
	mutable EXCII excii;
	struct TerminalSize {
		int columns = 80;
		int rows = 24;
	};

	TerminalSize terminalSize;

	struct InlineState {
		bool bold = false;
		bool italic = false;
		bool underline = false;
		bool strikethrough = false;
	};

	struct TableBlock {
		std::vector<std::vector<std::string>> rows;
	};

private:
	static std::string ltrim(const std::string& value) {
		std::size_t index = 0;
		while (index < value.size() && std::isspace(static_cast<unsigned char>(value[index]))) {
			++index;
		}
		return value.substr(index);
	}

	static std::string rtrim(const std::string& value) {
		if (value.empty()) {
			return value;
		}

		std::size_t index = value.size();
		while (index > 0 && std::isspace(static_cast<unsigned char>(value[index - 1]))) {
			--index;
		}
		return value.substr(0, index);
	}

	static std::string trim(const std::string& value) {
		return rtrim(ltrim(value));
	}

	static std::vector<std::string> splitLines(const std::string& text) {
		std::vector<std::string> lines;
		std::string current;

		for (char ch : text) {
			if (ch == '\n') {
				lines.push_back(current);
				current.clear();
			} else if (ch != '\r') {
				current.push_back(ch);
			}
		}

		lines.push_back(current);
		return lines;
	}

	static bool startsWith(const std::string& value, const std::string& prefix) {
		return value.size() >= prefix.size() && value.compare(0, prefix.size(), prefix) == 0;
	}

	static bool isBlankLine(const std::string& value) {
		return trim(value).empty();
	}

	static bool isDigitString(const std::string& value) {
		if (value.empty()) {
			return false;
		}

		for (char ch : value) {
			if (!std::isdigit(static_cast<unsigned char>(ch))) {
				return false;
			}
		}

		return true;
	}

	static bool isHorizontalRule(const std::string& line) {
		std::string value = trim(line);
		if (value.size() < 3) {
			return false;
		}

		char candidate = value[0];
		if (candidate != '-' && candidate != '*' && candidate != '_') {
			return false;
		}

		for (char ch : value) {
			if (ch != candidate && !std::isspace(static_cast<unsigned char>(ch))) {
				return false;
			}
		}

		return true;
	}

	static bool isTableSeparatorCell(const std::string& cell) {
		std::string value = trim(cell);
		if (value.size() < 3) {
			return false;
		}

		bool hasDash = false;
		for (char ch : value) {
			if (ch == '-') {
				hasDash = true;
				continue;
			}
			if (ch != ':') {
				return false;
			}
		}

		return hasDash;
	}

	static std::vector<std::string> splitTableRow(const std::string& line) {
		std::vector<std::string> cells;
		std::string current;
		bool started = false;

		for (char ch : line) {
			if (ch == '|') {
				if (started) {
					cells.push_back(trim(current));
					current.clear();
				} else {
					started = true;
				}
				continue;
			}

			if (started) {
				current.push_back(ch);
			}
		}

		if (!current.empty() || started) {
			cells.push_back(trim(current));
		}

		if (!cells.empty() && cells.front().empty()) {
			cells.erase(cells.begin());
		}
		if (!cells.empty() && cells.back().empty()) {
			cells.pop_back();
		}

		return cells;
	}

	static std::string repeatString(const std::string& value, std::size_t count) {
		std::string result;
		result.reserve(value.size() * count);
		for (std::size_t index = 0; index < count; ++index) {
			result += value;
		}
		return result;
	}

	static std::string readWholeStream(std::istream& input) {
		std::ostringstream buffer;
		buffer << input.rdbuf();
		return buffer.str();
	}

	static TerminalSize getTerminalSize() {
		TerminalSize size;
		struct winsize windowSize {};
		if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &windowSize) == 0) {
			if (windowSize.ws_col > 0) {
				size.columns = static_cast<int>(windowSize.ws_col);
			}
			if (windowSize.ws_row > 0) {
				size.rows = static_cast<int>(windowSize.ws_row);
			}
		}
		return size;
	}

	static std::vector<std::string> wrapPlainText(const std::string& text, std::size_t width) {
		if (width == 0) {
			return {text};
		}

		std::vector<std::string> lines;
		std::string currentLine;
		std::istringstream stream(text);
		std::string word;

		while (stream >> word) {
			if (currentLine.empty()) {
				currentLine = word;
				continue;
			}

			if (currentLine.size() + 1 + word.size() <= width) {
				currentLine += " ";
				currentLine += word;
			} else {
				lines.push_back(currentLine);
				currentLine = word;
			}
		}

		if (!currentLine.empty()) {
			lines.push_back(currentLine);
		}

		if (lines.empty()) {
			lines.push_back("");
		}

		return lines;
	}

	std::size_t contentWidth() const {
		if (terminalSize.columns <= 20) {
			return 20;
		}

		return static_cast<std::size_t>(terminalSize.columns - 2);
	}

	std::string buildInlinePrefix(const InlineState& state, const std::string& blockPrefix) const {
		std::string prefix = blockPrefix;

		if (state.bold) {
			prefix += excii.triggerStyleBold();
		}
		if (state.italic) {
			prefix += excii.triggerStyleItalic();
		}
		if (state.underline) {
			prefix += excii.triggerStyleUnderline();
		}
		if (state.strikethrough) {
			prefix += excii.triggerStyleStrikethrough();
		}

		return prefix;
	}

	std::string renderInlineText(const std::string& text, const std::string& blockPrefix) const {
		InlineState state;
		std::string output = blockPrefix;

		auto refreshPrefix = [&]() {
			output += excii.triggerStyleReset();
			output += buildInlinePrefix(state, blockPrefix);
		};

		for (std::size_t index = 0; index < text.size();) {
			char current = text[index];

			if (current == '\\' && index + 1 < text.size()) {
				output.push_back(text[index + 1]);
				index += 2;
				continue;
			}

			if (current == '`') {
				std::size_t end = text.find('`', index + 1);
				if (end == std::string::npos) {
					output.push_back(current);
					++index;
					continue;
				}

				std::string codeContent = text.substr(index + 1, end - index - 1);
				output += excii.triggerStyleReset();
				output += blockPrefix;
				output += excii.triggerColorBgStandard16(EXCII::BRIGHT_BLACK);
				output += excii.triggerColorFgStandard16(EXCII::BRIGHT_WHITE);
				output += codeContent;
				output += excii.triggerStyleReset();
				output += buildInlinePrefix(state, blockPrefix);
				index = end + 1;
				continue;
			}

			if (current == '[') {
				std::size_t closeBracket = text.find(']', index + 1);
				if (closeBracket != std::string::npos && closeBracket + 1 < text.size() && text[closeBracket + 1] == '(') {
					std::size_t closeParen = text.find(')', closeBracket + 2);
					if (closeParen != std::string::npos) {
						std::string label = text.substr(index + 1, closeBracket - index - 1);
						std::string target = text.substr(closeBracket + 2, closeParen - closeBracket - 2);

						output += excii.triggerStyleReset();
						output += blockPrefix;
						output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLUE);
						output += excii.triggerStyleUnderline();
						output += label;
						output += excii.triggerStyleReset();
						output += buildInlinePrefix(state, blockPrefix);
						output += " (";
						output += target;
						output += ")";
						index = closeParen + 1;
						continue;
					}
				}
			}

			if (index + 1 < text.size() && text.compare(index, 2, "**") == 0) {
				state.bold = !state.bold;
				refreshPrefix();
				index += 2;
				continue;
			}

			if (index + 1 < text.size() && text.compare(index, 2, "__") == 0) {
				state.underline = !state.underline;
				refreshPrefix();
				index += 2;
				continue;
			}

			if (index + 1 < text.size() && text.compare(index, 2, "~~") == 0) {
				state.strikethrough = !state.strikethrough;
				refreshPrefix();
				index += 2;
				continue;
			}

			if (current == '*') {
				if (!state.italic && index + 1 < text.size() && text.find('*', index + 1) != std::string::npos) {
					state.italic = !state.italic;
					refreshPrefix();
					++index;
					continue;
				} else if (state.italic) {
					state.italic = false;
					refreshPrefix();
					++index;
					continue;
				}
			}

			if (current == '_') {
				if (!state.italic && index + 1 < text.size() && text.find('_', index + 1) != std::string::npos) {
					state.italic = !state.italic;
					refreshPrefix();
					++index;
					continue;
				} else if (state.italic) {
					state.italic = false;
					refreshPrefix();
					++index;
					continue;
				}
			}

			output.push_back(current);
			++index;
		}

		if (!blockPrefix.empty() || state.bold || state.italic || state.underline || state.strikethrough) {
			output += excii.triggerStyleReset();
		}

		return output;
	}

	std::string renderWrappedParagraphText(const std::string& content) const {
		std::string output;
		for (const std::string& line : wrapPlainText(trim(content), contentWidth())) {
			output += renderInlineText(line, "");
			output += '\n';
		}
		return output;
	}

	std::string renderHeading(int level, const std::string& content) const {
		std::string prefix;
		std::string title = trim(content);

		switch (level) {
			case 1:
				prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_CYAN);
				prefix += excii.triggerStyleBold();
				prefix += excii.triggerStyleUnderline();
				break;
			case 2:
				prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_YELLOW);
				prefix += excii.triggerStyleBold();
				break;
			case 3:
				prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_GREEN);
				prefix += excii.triggerStyleBold();
				break;
			case 4:
				prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_MAGENTA);
				prefix += excii.triggerStyleBold();
				break;
			case 5:
				prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLUE);
				prefix += excii.triggerStyleBold();
				break;
			default:
				prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_WHITE);
				prefix += excii.triggerStyleBold();
				break;
		}

		std::string output;
		output += prefix;
		output += renderInlineText(title, prefix);
		output += excii.triggerStyleReset();
		output += '\n';

		if (level <= 2) {
			std::size_t ruleLength = std::max<std::size_t>(title.size(), 12);
			output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
			output += std::string(ruleLength, level == 1 ? '=' : '-');
			output += excii.triggerStyleReset();
			output += '\n';
		}

		return output;
	}

	std::string renderBlockQuote(const std::string& content, int level) const {
		std::string output;
		std::string prefix = repeatString("> ", static_cast<std::size_t>(std::max(level, 1)));

		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
		output += prefix;
		output += excii.triggerStyleReset();
		output += renderInlineText(trim(content), "");
		output += '\n';

		return output;
	}

	std::string renderParagraph(const std::string& content) const {
		return renderWrappedParagraphText(content);
	}

	std::string renderListItem(const std::string& line) const {
		std::string value = line;
		std::size_t leadingSpaces = 0;
		while (leadingSpaces < value.size() && value[leadingSpaces] == ' ') {
			++leadingSpaces;
		}

		std::size_t depth = leadingSpaces / 2;
		std::string indent = repeatString("  ", depth);
		std::string trimmed = ltrim(value);

		bool ordered = false;
		std::string body;
		std::string bullet;

		if (startsWith(trimmed, "- ") || startsWith(trimmed, "* ") || startsWith(trimmed, "+ ")) {
			bullet = "-";
			body = trimmed.substr(2);
		} else {
			std::size_t dot = trimmed.find('.');
			std::size_t spaceAfterDot = dot == std::string::npos ? std::string::npos : trimmed.find(' ', dot + 1);
			if (dot != std::string::npos && spaceAfterDot != std::string::npos && isDigitString(trimmed.substr(0, dot))) {
				ordered = true;
				bullet = trimmed.substr(0, dot) + ".";
				body = trimmed.substr(spaceAfterDot + 1);
			} else {
				return renderParagraph(line);
			}
		}

		std::string output;
		std::string checkboxPrefix;
		std::string bodyText = trim(body);
		if (startsWith(bodyText, "[ ] ")) {
			checkboxPrefix = "[ ] ";
			bodyText = bodyText.substr(4);
		} else if (startsWith(bodyText, "[x] ") || startsWith(bodyText, "[X] ")) {
			checkboxPrefix = "[x] ";
			bodyText = bodyText.substr(4);
		}

		std::size_t availableWidth = contentWidth();
		std::size_t visiblePrefixWidth = indent.size() + (ordered ? bullet.size() : 1) + 1 + checkboxPrefix.size();
		if (visiblePrefixWidth < availableWidth) {
			availableWidth -= visiblePrefixWidth;
		} else {
			availableWidth = 20;
		}

		std::string prefix;
		prefix += indent;
		prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_CYAN);
		prefix += ordered ? bullet : "-";
		prefix += excii.triggerStyleReset();
		prefix += ' ';
		if (!checkboxPrefix.empty()) {
			prefix += excii.triggerColorFgStandard16(EXCII::BRIGHT_YELLOW);
			prefix += checkboxPrefix;
			prefix += excii.triggerStyleReset();
		}

		std::string continuationPrefix = repeatString(" ", visiblePrefixWidth);
		bool firstLine = true;
		for (const std::string& wrappedLine : wrapPlainText(bodyText, availableWidth)) {
			output += prefix;
			output += renderInlineText(wrappedLine, "");
			output += '\n';
			if (firstLine) {
				prefix = continuationPrefix;
				firstLine = false;
			}
		}
		return output;
	}

	std::string renderHorizontalRule() const {
		std::string output;
		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
		output += std::string(60, '-');
		output += excii.triggerStyleReset();
		output += '\n';
		return output;
	}

	std::string renderCodeFenceOpen(const std::string& language) const {
		std::string output;
		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
		output += "--- code block";
		if (!language.empty()) {
			output += " [";
			output += language;
			output += "]";
		}
		output += " ---";
		output += excii.triggerStyleReset();
		output += '\n';
		return output;
	}

	std::string renderCodeFenceLine(const std::string& line) const {
		std::string output;
		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_WHITE);
		output += "| ";
		output += line.size() > contentWidth() ? line.substr(0, contentWidth()) : line;
		output += excii.triggerStyleReset();
		output += '\n';
		return output;
	}

	std::string renderCodeFenceClose() const {
		std::string output;
		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
		output += "--- end code block ---";
		output += excii.triggerStyleReset();
		output += '\n';
		return output;
	}

	std::string renderTable(const TableBlock& table) const {
		if (table.rows.empty()) {
			return "";
		}

		std::vector<std::size_t> widths;
		for (const auto& row : table.rows) {
			if (row.size() > widths.size()) {
				widths.resize(row.size(), 0);
			}
			for (std::size_t index = 0; index < row.size(); ++index) {
				widths[index] = std::max(widths[index], trim(row[index]).size());
			}
		}

		auto borderLine = [&](char left, char fill, char separator, char right) {
			std::string line;
			line.push_back(left);
			for (std::size_t index = 0; index < widths.size(); ++index) {
				line += std::string(widths[index] + 2, fill);
				if (index + 1 < widths.size()) {
					line.push_back(separator);
				}
			}
			line.push_back(right);
			return line;
		};

		std::string output;
		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
		output += borderLine('+', '-', '+', '+');
		output += excii.triggerStyleReset();
		output += '\n';

		for (std::size_t rowIndex = 0; rowIndex < table.rows.size(); ++rowIndex) {
			const auto& row = table.rows[rowIndex];
			bool headerRow = rowIndex == 0;

			output += excii.triggerColorFgStandard16(headerRow ? EXCII::BRIGHT_CYAN : EXCII::BRIGHT_WHITE);
			output += '|';
			for (std::size_t column = 0; column < widths.size(); ++column) {
				std::string cell = column < row.size() ? trim(row[column]) : "";
				output += ' ';
				output += cell;
				if (cell.size() < widths[column]) {
					output += std::string(widths[column] - cell.size(), ' ');
				}
				output += ' ';
				output += '|';
			}
			output += excii.triggerStyleReset();
			output += '\n';

			if (headerRow && table.rows.size() > 1) {
				output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
				output += borderLine('+', '-', '+', '+');
				output += excii.triggerStyleReset();
				output += '\n';
			}
		}

		output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
		output += borderLine('+', '-', '+', '+');
		output += excii.triggerStyleReset();
		output += '\n';

		return output;
	}

	bool isTableStart(const std::vector<std::string>& lines, std::size_t index) const {
		if (index + 1 >= lines.size()) {
			return false;
		}

		if (trim(lines[index]).find('|') == std::string::npos) {
			return false;
		}

		std::string separatorLine = trim(lines[index + 1]);
		if (separatorLine.find('|') == std::string::npos) {
			return false;
		}

		std::vector<std::string> cells = splitTableRow(separatorLine);
		if (cells.empty()) {
			return false;
		}

		for (const std::string& cell : cells) {
			if (!isTableSeparatorCell(cell)) {
				return false;
			}
		}

		return true;
	}

	TableBlock collectTable(const std::vector<std::string>& lines, std::size_t& index) const {
		TableBlock table;
		table.rows.push_back(splitTableRow(lines[index]));
		index += 2;

		while (index < lines.size()) {
			std::string line = lines[index];
			if (trim(line).empty() || trim(line).find('|') == std::string::npos) {
				break;
			}
			table.rows.push_back(splitTableRow(line));
			++index;
		}

		return table;
	}

	bool isHeadingLine(const std::string& line, int& level, std::string& content) const {
		std::string trimmed = ltrim(line);
		std::size_t count = 0;
		while (count < trimmed.size() && trimmed[count] == '#') {
			++count;
		}

		if (count == 0 || count > 6) {
			return false;
		}

		if (count >= trimmed.size() || trimmed[count] != ' ') {
			return false;
		}

		level = static_cast<int>(count);
		content = trimmed.substr(count + 1);
		return true;
	}

	bool isBlockQuoteLine(const std::string& line, int& level, std::string& content) const {
		std::string trimmed = ltrim(line);
		if (trimmed.empty() || trimmed[0] != '>') {
			return false;
		}

		level = 0;
		std::size_t index = 0;
		while (index < trimmed.size() && trimmed[index] == '>') {
			++level;
			++index;
			if (index < trimmed.size() && trimmed[index] == ' ') {
				++index;
			}
		}

		content = trimmed.substr(index);
		return level > 0;
	}

	bool isUnorderedListLine(const std::string& line) const {
		std::string trimmed = ltrim(line);
		return startsWith(trimmed, "- ") || startsWith(trimmed, "* ") || startsWith(trimmed, "+ ");
	}

	bool isOrderedListLine(const std::string& line) const {
		std::string trimmed = ltrim(line);
		std::size_t dot = trimmed.find('.');
		if (dot == std::string::npos || dot == 0 || dot + 1 >= trimmed.size() || trimmed[dot + 1] != ' ') {
			return false;
		}

		return isDigitString(trimmed.substr(0, dot));
	}

	bool isFencedCodeOpen(const std::string& line, std::string& language) const {
		std::string trimmed = ltrim(line);
		if (!startsWith(trimmed, "```")) {
			return false;
		}

		language = trim(trimmed.substr(3));
		return true;
	}

	bool isFencedCodeClose(const std::string& line) const {
		return startsWith(trim(ltrim(line)), "```");
	}

public:
	static void makeMD(const std::string& path) {
		exciiMarkdown renderer;
		renderer.makeMDImpl(path);
	}

private:
	exciiMarkdown() : terminalSize(getTerminalSize()) {}

	void makeMDImpl(const std::string& path) {
		std::string markdown;
		std::string sourceName = path;

		if (path == "-") {
			markdown = readWholeStream(std::cin);
			sourceName = "stdin";
		} else {
			std::ifstream input(path);
			if (!input.is_open()) {
				std::cerr << "Unable to open markdown file: " << path << '\n';
				return;
			}

			markdown = readWholeStream(input);
		}

		std::cout << renderMarkdown(markdown, sourceName) << std::flush;
	}

	std::string renderMarkdown(const std::string& markdown, const std::string& sourceName = "") const {
		std::vector<std::string> lines = splitLines(markdown);
		std::string output;
		bool inCodeFence = false;
		std::string codeLanguage;

		if (!sourceName.empty()) {
			output += excii.triggerColorFgStandard16(EXCII::BRIGHT_BLACK);
			output += "--- markdown preview: ";
			output += sourceName;
			output += " ---\n";
			output += excii.triggerStyleReset();
		}

		for (std::size_t index = 0; index < lines.size();) {
			std::string line = lines[index];

			if (inCodeFence) {
				if (isFencedCodeClose(line)) {
					output += renderCodeFenceClose();
					inCodeFence = false;
					codeLanguage.clear();
					++index;
					continue;
				}

				output += renderCodeFenceLine(line);
				++index;
				continue;
			}

			if (isBlankLine(line)) {
				output += '\n';
				++index;
				continue;
			}

			if (isFencedCodeOpen(line, codeLanguage)) {
				inCodeFence = true;
				output += renderCodeFenceOpen(codeLanguage);
				++index;
				continue;
			}

			int headingLevel = 0;
			std::string headingContent;
			if (isHeadingLine(line, headingLevel, headingContent)) {
				output += renderHeading(headingLevel, headingContent);
				++index;
				continue;
			}

			int quoteLevel = 0;
			std::string quoteContent;
			if (isBlockQuoteLine(line, quoteLevel, quoteContent)) {
				output += renderBlockQuote(quoteContent, quoteLevel);
				++index;
				continue;
			}

			if (isHorizontalRule(line)) {
				output += renderHorizontalRule();
				++index;
				continue;
			}

			if (isTableStart(lines, index)) {
				TableBlock table = collectTable(lines, index);
				output += renderTable(table);
				continue;
			}

			if (isUnorderedListLine(line) || isOrderedListLine(line)) {
				output += renderListItem(line);
				++index;
				continue;
			}

			output += renderParagraph(line);
			++index;
		}

		output += excii.triggerStyleReset();
		return output;
	}

	std::string renderMarkdownFile(const std::string& filePath) const {
		std::ifstream input(filePath);
		if (!input.is_open()) {
			return std::string();
		}

		std::ostringstream buffer;
		buffer << input.rdbuf();
		return renderMarkdown(buffer.str(), filePath);
	}
};

int main(){
    exciiMarkdown::makeMD("test.md");
    return 0;
}