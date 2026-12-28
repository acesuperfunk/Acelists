<div align="center">

```
 ▄▄▄·  ▄▄· ▄▄▄ .▄▄▌  ▪  .▄▄ · ▄▄▄▄▄.▄▄ · 
▐█ ▀█ ▐█ ▌▪▀▄.▀·██•  ██ ▐█ ▀. •██  ▐█ ▀. 
▄█▀▀█ ██ ▄▄▐▀▀▪▄██▪  ▐█·▄▀▀▀█▄ ▐█.▪▄▀▀▀█▄
▐█ ▪▐▌▐███▌▐█▄▄▌▐█▌▐▌▐█▌▐█▄▪▐█ ▐█▌·▐█▄▪▐█
 ▀  ▀ ·▀▀▀  ▀▀▀ .▀▀▀ ▀▀▀ ▀▀▀▀  ▀▀▀  ▀▀▀▀ 
```

</div>

# acelists v1.14

A free, open-source command-line C++ program that generates **wordlists (lists of possible passwords)**.

> ⚠️ **Legal notice:** not intended for unauthorized password cracking or any other illegal use. For educational purposes and legitimate testing only.

---

## Features

- **exhaustive** — an exhaustive wordlist with every possible combination
- **quick** — a smaller, faster wordlist
- keyword input (repeat as many as you like, until you enter `0`)
- important-date input, combined with the keywords
- saves the final wordlist to a `.txt` file

---

## Download & Run

```bash
git clone <your-repository-URL>.git
cd acelists
make 
make run
```

This builds and runs the program automatically — no manual compiling needed.

You only need `g++` installed:

```bash
sudo apt install g++
```

---

Made with 🖤 in C++