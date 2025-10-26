# BehaviourTree Library

A modular **Behaviour Tree** implementation in modern **C++20**.
This project provides a reusable core library for building AI agents with decision-making logic, such as those found in games and simulations.

---

## Overview

The `BehaviourTreeLib` defines a clean and extensible architecture for behaviour trees, composed of **Nodes**, **Composites**, **Decorators**, and **Leaf Nodes**.
It includes a simple **Blackboard** system for sharing state between nodes, and **Agent** classes that execute the trees.

The project demonstrates dynamic AI behaviour through player and enemy agents interacting in a simulation loop.

---

## Project Structure
```                  
├── BehaviourTree
│   ├── CMakeLists.txt              (Build logic for BehaviourTree)
│   ├── include
│   │   ├── BehaviourTree.h         (Main library interface & includes precompiled header directives)
│   │   ├── Core
│   │   │   ├── Composite.h         (Composite node definitions)
│   │   │   └── Node.h              (Base node class)
│   │   ├── Nodes
│   │   │   ├── Control Flow Nodes  (Composite nodes: Sequence, Selector)
│   │   │   ├── Decorator Nodes     (Nodes that modify a single child)
│   │   │   └── Leaf Nodes          (Action and Condition nodes)
│   │   │       ├── Action Nodes
│   │   │       └── Condition Nodes
│   │   └── System
│   │       ├── Agent.h             (The entity interacting with the tree)
│   │       └── Blackboard.h        (The shared data store)
│   └── src
│       └── BehaviourTree.cpp       (Core library implementation)
├── CMakeLists.txt                  (Top-level project configuration)
├── CMakePresets.json
├── LICENSE                         (Project license)
└── README.md                       (Project documentation)
```
---

## Build Instructions

### Prerequisites

* CMake 3.12+
* C++20-compatible compiler (MSVC, Clang, or GCC)

### Steps

Navigate to the project root and run the following commands:

```bash
# Create a build directory
mkdir build
cd build

# Generate platform-specific build files (e.g., Visual Studio solution or Makefiles)
cmake ..

# Build the executable (BehaviourTreeDemo)
cmake --build .

# Navigate to the executable folder
cd BehaviourTree

# Run the demo
./BehaviourTree
```

You should see a tick-by-tick simulation of player and enemy agents acting based on their behaviour trees.

---

## Behaviour Tree Structure

The project demonstrates a sample AI setup:

**Player Agent**

* Retreats when health is low
* Heals when needed
* Attacks enemies when safe

**Enemy Agent**

* Attacks when the player is near
* Patrols when the player is far away

The agents share information through the **Blackboard**, enabling dynamic and adaptive behaviour.

---

## Core Components

| Component  | Description                                           |
| ---------- | ----------------------------------------------------- |
| Node       | Abstract base class for all behaviour tree nodes.     |
| Composite  | Nodes that have children (e.g., Sequence, Selector).  |
| Decorator  | Modifies the behaviour of a single child node.        |
| Leaf Nodes | Action or Condition nodes that perform logic.         |
| Blackboard | Shared memory system for agents and nodes.            |
| Agent      | Entity that owns a behaviour tree and executes ticks. |

---

## Example Nodes

**Composite Nodes**

* C_Selector – Chooses the first succeeding child.
* C_Sequence – Executes children in order until one fails.

**Leaf Nodes**

* Action Nodes: L_Attack, L_Heal, L_Patrol, L_Retreat
* Condition Nodes: L_IsHealthLow, L_IsPlayerNear, L_NeedsHealing

**Decorator Nodes**

* D_Inverter – Inverts the result of its child node.

---
## Example Usage
```
auto root = std::make_unique<C_Selector>("PlayerRoot");
root->addChild(std::make_unique<L_Attack>());
root->addChild(std::make_unique<L_Retreat>());

Agent player("Player", std::move(root));
player.tick();
```

## Example Output

When running the simulation, you'll see console logs like:

```
=== TICK 1 ===
[Tick Selector] PlayerRoot
  [Tick Sequence] RetreatSequence
    [Tick] L_IsHealthLow
    [Result] L_IsHealthLow -> FAILURE
  [Result Sequence] RetreatSequence -> FAILURE
...
[Status] Player HP=80 | Enemies left=4
```

This represents the behaviour tree traversal and decision-making process per tick.

---

## Customization

You can extend the system by:

* Adding new Leaf Nodes (custom actions/conditions)
* Creating new Decorator or Composite nodes
* Modifying agent blackboard keys to represent different AI states

---

## Author

Ashley Low

Project developed as part of a programming portfolio.

[LinkedIn](https://www.linkedin.com/in/ashleyllj)
