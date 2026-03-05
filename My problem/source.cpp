#include <bits/stdc++.h>
using namespace std;

static vector<string> buffer;   // each element is one line (without '\n')
static int curRow, curCol;      // 0-based cursor position (row, column)

// Open a new notepad: one empty line, cursor at (0,0)
void init() {
    buffer.clear();
    buffer.emplace_back("");
    curRow = 0;
    curCol = 0;
}

// Type c at the cursor position; cursor moves right
void put_char(char c) {
    string &line = buffer[curRow];
    line.insert(line.begin() + curCol, c);
    ++curCol;
}

// Insert newline at cursor: split current line; cursor to start of new line
void put_enter() {
    string &line = buffer[curRow];
    string right = line.substr(curCol);
    line.resize(curCol);
    buffer.insert(buffer.begin() + curRow + 1, std::move(right));
    ++curRow;
    curCol = 0;
}

// Backspace: delete char to the left; if at column 0, merge with previous line
void backspace() {
    if (curCol > 0) {
        string &line = buffer[curRow];
        line.erase(curCol - 1, 1);
        --curCol;
    } else if (curRow > 0) {
        // Merge current line into previous line
        int prevRow = curRow - 1;
        int prevLen = (int)buffer[prevRow].size();
        buffer[prevRow] += buffer[curRow];
        buffer.erase(buffer.begin() + curRow);
        curRow = prevRow;
        curCol = prevLen;
    } else {
        // At very beginning of the document: nothing to delete
        // (Intentional no-op to mimic real notepad behavior)
    }
}

// Move cursor up by n rows (clamped to first row); keep column if possible
void move_cursor_up(int n) {
    curRow = max(0, curRow - n);
    if (curCol > (int)buffer[curRow].size()) curCol = (int)buffer[curRow].size();
}

// Move cursor down by n rows (clamped to last row); keep column if possible
void move_cursor_down(int n) {
    curRow = min((int)buffer.size() - 1, curRow + n);
    if (curCol > (int)buffer[curRow].size()) curCol = (int)buffer[curRow].size();
}

// Move cursor left within the current line
void move_cursor_left(int n) {
    curCol = max(0, curCol - n);
}

// Move cursor right within the current line
void move_cursor_right(int n) {
    curCol = min((int)buffer[curRow].size(), curCol + n);
}

// Save the note to contiguous memory d, joining lines with '\n' (no trailing '\n')
void close(char* d) {
    int idx = 0;
    int N = (int)buffer.size();
    for (int i = 0; i < N; ++i) {
        const string &line = buffer[i];
        if (!line.empty()) {
            memcpy(d + idx, line.data(), line.size());
            idx += (int)line.size();
        }
        if (i + 1 < N) {
            d[idx++] = '\n';
        }
    }
    d[idx] = '\0'; // null-terminate (not used by verify, but good practice)
}
