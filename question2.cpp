#include <iostream> // Input/output stream library
#include <stack>    // Stack container for LIFO (Last-In, First-Out) bracket tracking
#include <string>   // String class to store the input signal

using namespace std;

int main() {
    // Optimize standard I/O operations for faster execution in competitive programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    // Read the input bracket string; exit immediately if input is empty/invalid
    if (!(cin >> s)) return 0;

    // Stack to keep track of unmatched opening brackets
    stack<char> st;

    // Iterate through each character in the signal string
    for (char c : s) {
        // If the character is an opening bracket, push it onto the stack
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        } else {
            // Otherwise, it must be a closing bracket
            
            // If the stack is empty, there is no matching opening bracket for this closer
            if (st.empty()) {
                cout << "NO\n";
                return 0;
            }

            // Retrieve the most recent unmatched opening bracket
            char top = st.top();

            // Check if the current closing bracket matches the top opening bracket
            if ((c == ')' && top == '(') ||
                (c == '}' && top == '{') ||
                (c == ']' && top == '[')) {
                // Valid match found; remove the opening bracket from the stack
                st.pop();
            } else {
                // Mismatched bracket types (e.g., '(' closed by ']')
                cout << "NO\n";
                return 0;
            }
        }
    }

    // After processing all characters, the signal is balanced only if no opening brackets remain
    if (st.empty()) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }

    return 0;
}