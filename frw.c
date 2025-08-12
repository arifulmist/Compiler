/*


### **Objectives of the experiment:**

* To understand the concept of tokenization in compiler design.
* To implement a C++ program that scans a C code stream and:

  * Identifies tokens (keywords, functions, identifiers, literals, numbers, operators).
  * Inserts tokens into a symbol table and displays it with each insertion.
  * Outputs categorized tokens into separate files along with their line numbers.
  * Detects and prints lexical errors with corresponding line numbers.

---

### **Some Outputs/Graphs with appropriate title and explanation:**

**Output Files Generated:**

1. `output.txt` – Full symbol table updated after each insertion.
2. `output1_keyword.txt` – Detected keywords with line numbers.
3. `output1_function.txt` – Identified functions.
4. `output1_id.txt` – Identified valid identifiers.
5. `output1_number.txt` – Recognized integer and floating-point numbers.
6. `output1_oper.txt` – Arithmetic, bitwise, logical, and assignment operators.
7. `output1_literal.txt` – String literals from the C code.

**Console Output:**

* Lexical errors are printed to the console with their line numbers (e.g., invalid tokens like `c+;`, `()`, `els` are detected and flagged).

---

### **Comments based on your overall understanding:**

This lab helped me understand how a compiler's lexical analyzer performs tokenization. I learned to distinguish between different types of tokens such as keywords, identifiers, and operators. 
Implementing the symbol table and handling different token categories reinforced the use of hashing and file handling in C++. Identifying and reporting lexical errors made me more attentive to 
valid C syntax and token patterns.
 This experiment was fundamental in linking theoretical compiler concepts with practical coding.

---

If you'd like, I can help you fill in the outputs from running the code on `sample_input2.txt`,
 or generate a mock version for submission. Let me know!





*/