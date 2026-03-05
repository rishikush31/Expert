#include <iostream>
#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    Node *next, *prev,
        *down, *up, // only heads have this 
        *jump;
    int size; // storing size of line

    Node(char Ch) {
        ch = Ch;
        next = prev = down = up = jump = nullptr;
        size = 0;
    }

    bool isHead() {
        return ch == '#';
    }
};


#include <iostream>
#include <vector>
#include <string>
using namespace std;


Node *head;
Node *Cursor;
Node *Main_head;
int JUMP = 100;
int current_col = 0;

void print() {

    //return;
    Node* temp_head = Main_head;
    while (temp_head) {
        Node* t = temp_head;
        while (t) {
            cout << t->ch;
            if (t == Cursor)
                cout << '|';
            t = t->next;
        }
        cout << "  [curr: " << current_col << ", size: " << temp_head->size << "]";
        cout << endl;
        temp_head = temp_head->down;
    }
}

void performJump(Node* &curr, int count, int& size) {
    if (curr == nullptr) return;

    while ((curr->jump != nullptr && count >= JUMP) || (curr->next != nullptr && count >= 1)) {
        if (curr->jump != nullptr) {
            size += JUMP;
            count -= JUMP;
            curr = curr->jump;
        } else {
            size++;
            count -= 1;
            curr = curr->next;
        }
    }
}

bool setJump(Node* curr) {
    if (curr == nullptr) return false;

    Node* end = curr->next;
    for (int i = 1; i < JUMP && end != nullptr; i++) end = end->next;

    curr->jump = end;
    return true;
}

void init() {
    head = new Node('#');
    Main_head = head;
    Cursor = head;
    current_col = 0;
}

void put_char(char c) {


    Node *_ins = new Node(c);
    _ins->prev = Cursor;
    _ins->next = Cursor->next;

    if (Cursor->next != nullptr)
        Cursor->next->prev = _ins;

    Cursor->next = _ins;

    Node* pr = _ins->prev;
    int n = JUMP + 1;
    while (n-- && setJump(pr)) pr = pr->prev;

    Cursor = _ins;
    current_col++;
    head->size++;

    print();
}

void put_enter() {


    Node* pr = Cursor;
    Node* ed = Cursor;
    int size = 0;
    performJump(ed, 1e9, size);

    Node* nwh = new Node('#');
    if(head->down)
        head->down->up = nwh;
    nwh->down = head->down;
    head->down = nwh;
    nwh->up = head;

    nwh->next = pr->next;
    if(pr->next) pr->next->prev = nwh;
    Cursor->next = nullptr;

    int n = JUMP + 1;
    while (n-- && setJump(pr)) pr = pr->prev;

    head->size -= size;
    head = head->down;
    head->size = size;
    Cursor = head;
    current_col = 0;

    print();
}
void backspace() {


    //cout << "\n--- BACKSPACE CALLED ---" << endl;
    //cout << "Cursor at: " << (Cursor ? Cursor->ch : 'X') << ", current_col: " << current_col << ", head size: " << head->size << endl;

    if (!Cursor->isHead()) {
        //cout << "Case: deleting a normal character" << endl;

        Cursor->prev->next = Cursor->next;
        if(Cursor->next) Cursor->next->prev = Cursor->prev;

        Cursor = Cursor->prev;
        current_col--;

        Node* prev_last = Cursor;
        int n = JUMP + 1;
        while (n-- && setJump(prev_last)) prev_last = prev_last->prev;

        head->size--;
        //cout << "Deleted char, new current_col: " << current_col << ", head size: " << head->size << endl;
        print();
        return;
    }

    //cout << "Case: Cursor at head" << endl;

    if (!head->up) {
        //cout << "Head has no upper head" << endl;
        print();
        return;
    }

    if (head->up->size == 0) {
       // cout << "Upper head is empty" << endl;
        if (head->up->up) {
            //cout << "Moving two heads up" << endl;
            head->up->up->down = head;
            head->up = head->up->up;
        } else {
            //cout << "No head above upper head" << endl;
            head->up = nullptr;
            Main_head = head;
        }
        print();
        return;
    } else if (head->size == 0) {
        //cout << "Current head is empty, merging with upper head" << endl;
        if (head->up) head->up->down = head->down;
        if (head->down) head->down->up = head->up;
        head = head->up;

        Node* prev_last = head->next;
        int size = 0;
        performJump(prev_last, 1e9, size);

        Cursor = prev_last;
        current_col = head->size;
        //cout << "Cursor moved to last of upper head, current_col: " << current_col << endl;
        print();
        return;
    }

    //cout << "Merging current head with upper head" << endl;
    Node* prev_head = head->up;
    Node* prev_last = head->up->next;
    int size = 0;
    performJump(prev_last, 1e9, size);

    //cout << "prev_last points at: " << (prev_last ? prev_last->ch : 'X') << endl;

    current_col = head->up->size;

    prev_last->next = head->next;
    head->next->prev = prev_last;

    head->up->down = head->down;
    if(head->down)
        head->down->up = head->up;

    Cursor = prev_last;

    int n = JUMP + 1;
    while (n-- && setJump(prev_last)) prev_last = prev_last->prev;

    head->up->size += head->size;
    head = head->up;

    //cout << "After merging, cursor at: " << (Cursor ? Cursor->ch : 'X') << ", current_col: " << current_col << ", head size: " << head->size << endl;

    print();
}


void move_cursor_up(int n) {


    while (n && head->up) {
        head = head->up;
        n--;
    }

    Node* c = head;
    int size = 0;
    int jmp = current_col;
    if (head->size < jmp) jmp = head->size;
    performJump(c, jmp, size);

    Cursor = c;
    current_col = jmp;

    print();
}

void move_cursor_down(int n) {


    while (n && head->down) {
        head = head->down;
        n--;
    }

    Node* c = head;
    int size = 0;
    int jmp = current_col;
    if (head->size < jmp) jmp = head->size;
    performJump(c, jmp, size);

    Cursor = c;
    current_col = jmp;

    print();
}

void move_cursor_left(int n) {

    while (n && Cursor->prev) {
        Cursor = Cursor->prev;
        current_col--;
        n--;
    }

    print();
}

void move_cursor_right(int n) {

    while (n && Cursor->next) {
        current_col++;
        Cursor = Cursor->next;
        n--;
    }

    print();
}
void close(char* d) {
    int DS = 0;
    Node* temp_head = Main_head;

    while (temp_head) {
        Node* head = temp_head->next;
        while (head) {
            d[DS++] = head->ch;
            head = head->next;
        }
        d[DS++] = '\n';
        temp_head = temp_head->down;
    }

    for(int i = 0 ; i < DS ; i++){
        // cout << d[i] ;
    }
    cout<<endl;

    print();
}
