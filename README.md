# 🌳 Binary Search Tree (BST) in C++

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus)
![Status](https://img.shields.io/badge/Status-Complete-success?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)

A complete, interactive **Binary Search Tree (BST)** implementation in C++ with full CRUD operations, all three tree traversals, height/statistics calculation, and a clean **ASCII tree visualization** printed directly in the console.

---

## ✨ Features

- ➕ **Insert** single or multiple values at once
- ❌ **Delete** with all 3 cases handled (leaf, one child, two children — inorder successor)
- 🔍 **Search** for any value
- 🌲 **ASCII tree printout** — visualize the tree structure in the terminal
- 🔁 **Traversals** — Inorder (sorted), Preorder, Postorder
- 📏 **Height calculation**
- 📊 **Statistics** — node count, height, min, max value
- 🛡️ Input validation for invalid menu choices
- 🧹 Proper memory cleanup (destructor frees all nodes)

---

## 🌲 ASCII Tree Visualization

The tree is printed **rotated 90°** (root on the left, branches grow rightward) — this is the cleanest way to display a BST in a terminal without overlapping nodes.

### Example

Inserting: `50, 30, 70, 20, 40, 60, 80, 10, 25`

```
--- ASCII Tree (rotated, root on left) ---
        ┌── 80
    ┌── 70
    │   └── 60
50
    │   ┌── 40
    └── 30
        │   ┌── 25
        └── 20
            └── 10
```

> 🔄 Tip: Tilt your head left! Root `50` is on the left, larger values branch up-right, smaller values branch down-left — exactly like a real BST.

---

## 🧰 Tech & Concepts Used

| Concept | Where it's used |
|---------|------------------|
| **Recursion** | Insert, delete, search, traversals, height |
| **Pointers & dynamic memory** | `Node*` structure, `new`/`delete` |
| **OOP (Classes)** | `BST` class encapsulates all logic |
| **STL `vector`** | Storing traversal results |
| **Tree algorithms** | Inorder successor for deletion |
| **Recursive tree printing** | ASCII visualization with prefixes |

---

## 📂 Project Structure

```
bst-cpp/
│
├── bst_tree.cpp   # Main source code
└── README.md      # Project documentation
```

---

## 🚀 How to Compile & Run

### Requirements
- A C++ compiler (g++ recommended) supporting **C++17**

### Steps

1. **Clone this repository**
   ```bash
   git clone https://github.com/YOUR_USERNAME/bst-cpp.git
   cd bst-cpp
   ```

2. **Compile the program**
   ```bash
   g++ -std=c++17 -o bst bst_tree.cpp
   ```

3. **Run it**
   ```bash
   ./bst        # Linux/Mac
   bst.exe      # Windows
   ```

---

## 📱 Menu Preview

```
========== Binary Search Tree Menu ==========
1. Insert a value
2. Delete a value
3. Search for a value
4. Display tree (ASCII)
5. Inorder traversal (sorted)
6. Preorder traversal
7. Postorder traversal
8. Show tree height
9. Show statistics
10. Insert multiple values at once
11. Exit
===============================================
Enter your choice:
```

---

## 📊 Sample Output

```
Inorder (Sorted): 10, 20, 25, 30, 40, 50, 60, 70, 80
Preorder: 50, 30, 20, 10, 25, 40, 70, 60, 80
Postorder: 10, 25, 20, 40, 30, 60, 80, 70, 50

Total nodes: 9
Height: 3
Minimum value: 10
Maximum value: 80
```

---

## 🧠 How Deletion Works

The trickiest part of a BST is deleting a node with **two children**. This implementation handles all 3 cases:

1. **Leaf node** → simply removed
2. **One child** → child replaces the node
3. **Two children** → replaced with the **inorder successor** (smallest value in the right subtree), then that successor is removed from its original position

---

## 🛠️ Possible Improvements

- [ ] Convert to a **self-balancing tree** (AVL / Red-Black Tree)
- [ ] Add **level-order (BFS) traversal**
- [ ] Support **generic types** using templates (`template <typename T>`)
- [ ] Add **serialization** — save/load tree from a file
- [ ] Build a **GUI visualizer** using SFML or a web frontend

---

## 📜 License

This project is licensed under the **MIT License** — free to use, modify, and distribute.

---

## 🙋‍♂️ Author

**Sarthak Gote**
- GitHub: [@sarthak-1285](https://github.com/sarthak-1285)

---

## ⭐ Support

If this project helped you, consider giving it a **⭐ star** on GitHub!

---

*Built with C++ and recursion 🌳*
