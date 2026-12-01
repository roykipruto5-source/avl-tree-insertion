# AVL Tree Insertion Flow Chart

```mermaid
flowchart TD
    A([Start]) --> B[Insert new element like a normal BST]
    B --> C[Update heights going back up]
    C --> D[Check balance factor of each node]
    D --> E{Balance factor between -1 and 1?}
    E -- Yes --> F[Tree is balanced]
    E -- No --> G{Which case?}
    G -- Left-Left --> H[Right rotation]
    G -- Right-Right --> I[Left rotation]
    G -- Left-Right --> J[Left rotation then Right rotation]
    G -- Right-Left --> K[Right rotation then Left rotation]
    H --> L[Tree is balanced]
    I --> L
    J --> L
    K --> L
    F --> M([End])
    L --> M
```
