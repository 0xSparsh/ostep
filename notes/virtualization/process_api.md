# Chapter 5: Process API (OSTEP)

> Revision notes on how Unix programs create, control and connect processes. Examples are C++ with POSIX calls (Linux, macOS, WSL).

## Contents

1. [Program vs process](#1-program-vs-process)
2. [fork()](#2-fork)
3. [wait() and waitpid()](#3-wait-and-waitpid)
4. [exec()](#4-exec)
5. [File descriptors and redirection](#5-file-descriptors-and-redirection)
6. [Pipes](#6-pipes)
7. [Mini shell](#7-mini-shell)
8. [Signals and monitoring](#8-signals-and-monitoring)
9. [Common mistakes](#9-common-mistakes)

---

## 1. Program vs process

- **Program:** a passive file containing instructions.
- **Process:** a running instance of a program, with its own execution state and resources.
- **PID:** the process identifier. Use `getpid()` for your own and `getppid()` for the parent's.

| Part of a process | Holds |
|---|---|
| Text | Machine instructions |
| Data | Initialized globals and statics |
| BSS | Uninitialized or zero-initialized globals and statics |
| Heap | Dynamic allocations |
| Stack | Function calls and local variables |
| Registers, program counter | Current execution state |
| File descriptors | Open files and I/O resources |

**States:** new → ready ⇄ running → terminated. A running process that waits for an event moves to waiting, then back to ready.

## 2. fork()

Creates a **child** that is a near-copy of the **parent**. Both continue from the point where `fork()` returns.

| Return value | Meaning |
|---|---|
| `-1` | Failed, no child created |
| `0` | You are in the child |
| `> 0` | You are in the parent (value is the child's PID) |

```cpp
#include <cstdio>
#include <iostream>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int number = 100;
    pid_t rc = fork();

    if (rc < 0) {
        perror("fork");
        return 1;
    }
    if (rc == 0) {
        number = 200;   // changes only the child's copy
        std::cout << "Child: " << number << '\n';
    } else {
        wait(nullptr);
        std::cout << "Parent: " << number << '\n';   // still 100
    }
    return 0;
}
```

- **Separate address spaces:** changes to ordinary variables are not shared.
- **Copy-on-write:** physical pages are shared until one process writes to them.
- **Open files are different:** parent and child share the same open file description, including the file offset.
- **Scheduling is nondeterministic:** either process may run first, or both may run in parallel on different cores.
- **Context switch:** the OS saves one process's CPU state and restores another's.
- **Buffering trap:** unflushed output is copied into the child and can be printed twice. Flush before `fork()`.
- **Multithreaded programs:** only the calling thread exists in the child. Call only async-signal-safe functions before `exec()`.

## 3. wait() and waitpid()

The parent blocks until a child changes state (usually terminates), then collects its status.

```cpp
pid_t wait(int* status);
pid_t waitpid(pid_t pid, int* status, int options);
```

- `wait()` takes any child.
- `waitpid()` can select a child (`pid > 0`), any child (`-1`) or a process group (`0` or `< -1`).
- `WNOHANG` makes `waitpid()` return immediately if there is nothing to report.

| Macro | Tells you |
|---|---|
| `WIFEXITED(status)` | Child exited normally |
| `WEXITSTATUS(status)` | Its exit code |
| `WIFSIGNALED(status)` | Child was killed by a signal |
| `WTERMSIG(status)` | Which signal |

**Zombie vs orphan**

- **Zombie:** the child has terminated but has not been reaped. It uses no CPU but still occupies a process-table entry.
- **Orphan:** the parent has terminated while the child is still running. It is adopted by a subreaper or `init`.

## 4. exec()

Replaces the **current process's program image**. It does not create a process.

- The PID stays the same.
- On success it **never returns**. On failure it returns `-1`.
- Open file descriptors survive, unless marked `FD_CLOEXEC`.

Variants: `execl`, `execlp`, `execle`, `execv`, `execvp`, `execvpe` (GNU extension).

| Letter | Meaning |
|---|---|
| `l` | Arguments passed as a list |
| `v` | Arguments passed as an array (vector) |
| `p` | Search `PATH` |
| `e` | Supply an environment |

**The core pattern: fork → exec → wait**

```cpp
pid_t rc = fork();

if (rc < 0) {
    perror("fork");
} else if (rc == 0) {
    char* args[] = {(char*)"ls", (char*)"-l", nullptr};   // must end in nullptr
    execvp(args[0], args);
    perror("execvp");   // reached only if exec failed
    _exit(127);         // skips inherited buffer flushing and exit handlers
} else {
    waitpid(rc, nullptr, 0);
}
```

**Why are fork and exec separate?** The child can set up redirection, pipes, environment and working directory before running the new program.

## 5. File descriptors and redirection

A file descriptor is a small non-negative integer that refers to an open I/O resource.

| FD | Name | C++ stream |
|---|---|---|
| 0 | `STDIN_FILENO` | `std::cin` |
| 1 | `STDOUT_FILENO` | `std::cout` |
| 2 | `STDERR_FILENO` | `std::cerr` |

- `open()` returns the **lowest free descriptor**, so `close(1)` followed by `open()` redirects stdout (assuming 0 is open).
- `dup2(oldfd, newfd)` is clearer: `newfd` now refers to the same open file description as `oldfd`.

**Output redirection (`ls -l > output.txt`)**, run in the child before `exec`:

```cpp
// needs <fcntl.h>
int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
if (fd < 0) { perror("open"); _exit(1); }
if (dup2(fd, STDOUT_FILENO) < 0) { perror("dup2"); _exit(1); }
close(fd);
```

- **Input redirection (`sort < names.txt`):** open with `O_RDONLY` and `dup2` onto `STDIN_FILENO`.
- **Append (`>>`):** use `O_APPEND` instead of `O_TRUNC`.
- **`0644`:** owner read/write, others read (subject to `umask`).

## 6. Pipes

A kernel buffer for inter-process communication. `pipe(fd)` gives `fd[0]` to **read** and `fd[1]` to **write**.

- Reading an empty pipe blocks while a writer still exists.
- Writing to a full pipe blocks until data is read.
- **EOF arrives only when every write end is closed**, so close unused ends in all processes.

**`ls | wc -l`**

```cpp
#include <cstdio>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int fd[2];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }

    pid_t first = fork();
    if (first < 0) { perror("fork"); return 1; }
    if (first == 0) {                  // writer: ls
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp("ls", "ls", (char*)nullptr);
        perror("execlp");
        _exit(127);
    }

    pid_t second = fork();
    if (second < 0) { perror("fork"); return 1; }
    if (second == 0) {                 // reader: wc -l
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp("wc", "wc", "-l", (char*)nullptr);
        perror("execlp");
        _exit(127);
    }

    close(fd[0]);                      // parent must close both
    close(fd[1]);
    waitpid(first, nullptr, 0);
    waitpid(second, nullptr, 0);
    return 0;
}
```

## 7. Mini shell

A shell is a user program that loops: read → parse → fork → exec → wait.

```cpp
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

int main() {
    std::string line;
    while (std::cout << "myshell> " << std::flush && std::getline(std::cin, line)) {
        if (line == "exit") break;

        std::stringstream ss(line);
        std::vector<std::string> args;
        for (std::string word; ss >> word;) args.push_back(word);
        if (args.empty()) continue;

        std::vector<char*> argv;
        for (auto& a : args) argv.push_back(a.data());   // C++17
        argv.push_back(nullptr);

        pid_t rc = fork();
        if (rc < 0) {
            perror("fork");
        } else if (rc == 0) {
            execvp(argv[0], argv.data());
            perror("execvp");
            _exit(127);
        } else {
            waitpid(rc, nullptr, 0);
        }
    }
    return 0;
}
```

Not supported: pipes, redirection, quoting, background jobs or `cd` (which must be a shell built-in).

## 8. Signals and monitoring

A **signal** is an asynchronous notification. `kill(pid, sig)` **sends** a signal and does not necessarily kill. Permission rules apply.

| Signal | Effect by default | Can be caught or ignored? |
|---|---|---|
| `SIGINT` | Terminate (Ctrl+C) | Yes |
| `SIGTERM` | Terminate (polite request) | Yes |
| `SIGKILL` | Terminate | **No** |
| `SIGSTOP` | Stop | **No** |
| `SIGCONT` | Continue | Yes |
| `SIGCHLD` | Ignored (child changed state) | Yes |

**Handling a signal**

```cpp
// needs <signal.h>
volatile sig_atomic_t interrupted = 0;
void handler(int) { interrupted = 1; }   // keep it minimal, no std::cout

// inside main()
struct sigaction sa{};
sa.sa_handler = handler;
sigemptyset(&sa.sa_mask);
sigaction(SIGINT, &sa, nullptr);
```

**Tools**

- `ps -f`: your processes, with PID and PPID.
- `ps -ef --forest`: all processes as a tree (Linux).
- `top`: live CPU and memory use (`q` quit, `P` sort by CPU, `M` sort by memory, `k` send signal).

## 9. Common mistakes

- Assuming the parent or child runs first.
- Thinking `exec()` creates a process.
- Thinking `fork()` immediately copies all physical memory.
- Forgetting to `wait()`, which leaves zombies.
- Leaving pipe ends open, so readers never see EOF.
- Omitting the final `nullptr` in exec arguments.
- Using `exit()` instead of `_exit()` after a failed exec in the child.
- Letting children continue a `fork()` loop and create more children.


**Compile:** `g++ -std=c++17 -Wall -Wextra file.cpp -o file`

**Docs:** `man 2 fork`, `man 2 waitpid`, `man 3 exec`, `man 2 pipe`, `man 2 dup2`, `man 2 sigaction`