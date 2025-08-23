#include <bits/stdc++.h>
using namespace std;

struct Message {
    long long id{};
    string text;
    chrono::system_clock::time_point ts;
};

static string formatTime(const chrono::system_clock::time_point &tp) {
    using namespace chrono;
    auto t = system_clock::to_time_t(tp);
    std::tm bt{};
#ifdef _WIN32
    localtime_s(&bt, &t);
#else
    localtime_r(&t, &bt);
#endif
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &bt);
    // Append milliseconds
    auto ms = duration_cast<milliseconds>(tp.time_since_epoch()) % 1000;
    char out[80];
    snprintf(out, sizeof(out), "%s.%03lld", buf, (long long)ms.count());
    return string(out);
}

class ChatHistoryManager {
public:
    void enqueueMessage(const string &text) {
        Message m{nextId++, text, chrono::system_clock::now()};
        incoming.push(m);
    }

    // Process the next incoming message (simulate sending/storing it)
    bool processNext() {
        if (incoming.empty()) return false;
        Message m = incoming.front();
        incoming.pop();
        history.push_back(m);
        // Record an undo action: we added a message to history
        undoStack.push({m});
        // any new action clears the redo stack
        clearStack(redoStack);
        return true;
    }

    // Undo the most recent processed message (pop from history)
    bool undoLast() {
        if (undoStack.empty()) return false;
        Message act = undoStack.top();
        undoStack.pop();
        if (!history.empty() && history.back().id == act.id) {
            history.pop_back();
            redoStack.push(act);
            return true;
        }
        // Fallback search (should rarely happen if invariants hold)
        auto it = find_if(history.rbegin(), history.rend(), [&](const Message &m){return m.id==act.id;});
        if (it != history.rend()) {
            history.erase(next(it).base());
            redoStack.push(act);
            return true;
        }
        return false;
    }

    // Redo the most recently undone message (re-append to history)
    bool redoLast() {
        if (redoStack.empty()) return false;
        Message act = redoStack.top();
        redoStack.pop();
        history.push_back(act);
        undoStack.push(act);
        return true;
    }

    void listIncoming(ostream &os) const {
        queue<Message> q = incoming; // copy to iterate
        if (q.empty()) { os << "(incoming queue is empty)\n"; return; }
        os << "Incoming Queue (front -> back):\n";
        while (!q.empty()) {
            const auto &m = q.front();
            os << "  [" << m.id << "] " << formatTime(m.ts) << " | " << m.text << '\n';
            q.pop();
        }
    }

    void listHistory(ostream &os) const {
        if (history.empty()) { os << "(history is empty)\n"; return; }
        os << "History (oldest -> newest):\n";
        for (auto &m : history) {
            os << "  [" << m.id << "] " << formatTime(m.ts) << " | " << m.text << '\n';
        }
    }

    void debugStacks(ostream &os) const {
        os << "Undo Stack (top first):\n";
        printStack(undoStack, os);
        os << "Redo Stack (top first):\n";
        printStack(redoStack, os);
    }

private:
    long long nextId{1};
    queue<Message> incoming;          // Queue for incoming messages
    vector<Message> history;          // Committed/processed messages
    stack<Message> undoStack;         // Undo actions (latest processed messages)
    stack<Message> redoStack;         // Redo actions

    static void clearStack(stack<Message> &st) {
        while (!st.empty()) st.pop();
    }

    static void printStack(stack<Message> st, ostream &os) { // pass by value to copy
        if (st.empty()) { os << "  (empty)\n"; return; }
        while (!st.empty()) {
            const auto &m = st.top();
            os << "  [" << m.id << "] " << formatTime(m.ts) << " | " << m.text << '\n';
            st.pop();
        }
    }
};

static void printHelp() {
    cout << "\nCommands:\n"
         << "  enqueue <text>    : Add a message to the incoming queue\n"
         << "  process           : Move the oldest incoming message to history (and record undo)\n"
         << "  undo              : Undo the last processed message\n"
         << "  redo              : Redo the last undone message\n"
         << "  list incoming     : Show incoming queue\n"
         << "  list history      : Show committed history\n"
         << "  debug             : Show undo/redo stacks (for learning/testing)\n"
         << "  help              : Show this help\n"
         << "  exit              : Quit\n\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ChatHistoryManager mgr;
    printHelp();

    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        // Trim leading spaces
        auto ltrim = [](string &s){ s.erase(s.begin(), find_if(s.begin(), s.end(), [](int ch){return !isspace(ch);})); };
        auto rtrim = [](string &s){ s.erase(find_if(s.rbegin(), s.rend(), [](int ch){return !isspace(ch);} ).base(), s.end()); };
        ltrim(line); rtrim(line);
        if (line.empty()) continue;

        // Split command and payload
        string cmd, arg;
        {
            stringstream ss(line);
            ss >> cmd;
            getline(ss, arg);
            if (!arg.empty() && arg[0] == ' ') arg.erase(arg.begin());
        }

        if (cmd == "enqueue") {
            if (arg.empty()) {
                cout << "Provide message text. Example: enqueue Hello world!\n";
                continue;
            }
            mgr.enqueueMessage(arg);
            cout << "Enqueued message: " << arg << "\n";
        } else if (cmd == "process") {
            if (mgr.processNext()) cout << "Processed one message.\n";
            else cout << "No incoming messages to process.\n";
        } else if (cmd == "undo") {
            if (mgr.undoLast()) cout << "Undid last processed message.\n";
            else cout << "Nothing to undo.\n";
        } else if (cmd == "redo") {
            if (mgr.redoLast()) cout << "Redid last undone message.\n";
            else cout << "Nothing to redo.\n";
        } else if (cmd == "list") {
            if (arg == "incoming") mgr.listIncoming(cout);
            else if (arg == "history") mgr.listHistory(cout);
            else cout << "Usage: list incoming | list history\n";
        } else if (cmd == "debug") {
            mgr.debugStacks(cout);
        } else if (cmd == "help") {
            printHelp();
        } else if (cmd == "exit" || cmd == "quit") {
            cout << "Bye!\n";
            break;
        } else {
            cout << "Unknown command. Type 'help' for options.\n";
        }
    }
    return 0;
}
