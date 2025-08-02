# 🧙‍♂️ Witcher Tracker

**Witcher Tracker** is a modular C++ simulation system that parses a grammar-driven input and performs in-game operations like collecting, using, crafting, and battling, mimicking mechanics found in RPGs like The Witcher series.

## 🎯 Project Overview

The goal is to simulate a scenario where a player-controlled witcher executes a series of scripted commands in a fantasy environment. These commands involve interacting with various systems, such as:

- **Inventory management**
- **Crafting potions using formulas**
- **Fighting monsters from a bestiary**
- **Tracking and validating grammar-driven commands**

All behavior is defined and driven by an input script following a strict grammar. The system validates and processes commands dynamically and produces a structured output.

## 🧩 Components

- `WitcherTracker.h`: Central logic that controls the simulation and dispatches commands
- `Inventory.h`: Manages item storage, usage, and capacity
- `PotionFormula.h` + `Recipe.h`: Allow potion crafting from raw materials
- `Bestiary.h`: Stores monster data for battles
- `Validator.h`: Validates syntactic correctness of incoming commands
- `StringUtil.h` & `Util.h`: Support parsing, formatting, and utility operations
- `Item.h`: Base representation for all in-game items

## 🛠️ Features

- Robust **grammar validation** using token-based parsing
- Modular and extensible **object-oriented design**
- Efficient **lookup and validation** using custom-built utilities
- State tracking for:
  - Witcher’s position, health, and potions
  - Inventory contents
  - Encountered monsters and crafted potions
- Semantic error checking and detailed **error reporting**

## 💡 Design Highlights

- Designed with **separation of concerns**: validation, state management, crafting, and combat are decoupled
- Implements **custom parsers** instead of using external libraries
- Focuses on clarity, modularity, and correctness over optimization

This project demonstrates strong grasp of advanced C++ features like abstraction, class design, pointer safety, and deterministic simulation. It is well-suited for showcasing algorithmic thinking, grammar parsing, and game system architecture.
