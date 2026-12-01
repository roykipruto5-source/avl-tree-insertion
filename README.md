# AVL Tree Insertion (C++)

A C++ implementation of AVL tree insertion that detects imbalance after each insert and corrects it with rotations. Built for the DSA_2 task.

## Files

- `avl_tree.cpp`: the implementation
- `flowchart.md`: flow chart of the insertion logic
- `README.md`: this file

## How it works

1. Insert the key like a normal binary search tree (duplicates are ignored).
2. On the way back up, update each node's height.
3. Compute the balance factor: `height(left) - height(right)`.
4. If it is outside the range -1 to 1, fix it with a rotation:

| Case | Condition | Fix |
|------|-----------|-----|
| Left-Left | b > 1 and key < left.key | Right rotation |
| Right-Right | b < -1 and key > right.key | Left rotation |
| Left-Right | b > 1 and key > left.key | Left rotation on left child, then right rotation |
| Right-Left | b < -1 and key < right.key | Right rotation on right child, then left rotation |

## Build and run

```
g++ -o avl avl_tree.cpp
./avl
```

## Task and result

Elements inserted in order: `40, 30, 50, 20, 60, 35, 45, 46, 41, 70`, then `44`.

Before inserting 44 the tree is balanced with 40 as the root. Inserting 44 makes node 40 unbalanced (balance factor -2) in a Right-Left case, which is fixed by rotating right at 50 and then left at 40.

Final tree:

```
            45
          /    \
        40      50
       /  \    /  \
     30   41  46   60
    /  \     \       \
  20   35    44      70
```

- Preorder: `45 40 30 20 35 41 44 50 46 60 70`
- Inorder: `20 30 35 40 41 44 45 46 50 60 70`

## Complexity

- Insertion: O(log n)
- Space: O(n)
