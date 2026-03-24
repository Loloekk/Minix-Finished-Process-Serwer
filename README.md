# MINIX Finished Process Server

This project involves the extension of the **MINIX 3.2.1** operating system by implementing a specialized system server. The server's primary responsibility is to track and notify other processes about the termination of specific target processes.

This project was completed as part of the **Operating Systems** course within the **Theoretical Computer Science** program at the **Jagiellonian University (UJ)**.

## Project Overview

The core of the project is a new system service that manages process exit notifications through two distinct interfaces: one for system processes and one for general user-space processes.

### 1. System Process Interface
Implemented within the system library (e.g., `lib/libsys/`), this interface allows system-level entities to "subscribe" to the lifecycle of other processes:

* **`watch_exit(endpoint_t ep)`**: Registers interest in the termination of a process identified by its endpoint.
* **`cancel_watch_exit(endpoint_t ep)`**: Cancels a previously registered subscription.
* **Notification Mechanism**: When an observed process terminates, the server sends a `notify` message to all subscribing processes.
* **`query_exit(endpoint_t *epp)`**: A non-blocking function used to retrieve the ID of a terminated observed process. It also returns the count of pending termination events yet to be processed by the caller.

### 2. User-Space Interface
Implemented in the standard C library (`lib/libc/sys-minix/`), providing a synchronization primitive for any process:

* **`wait_exit(pid_t p)`**: A blocking call that suspends the calling process until the process with the given PID terminates. 
* **Signal Handling**: The implementation ensures that if a blocked process receives a signal, the call is interrupted, returning `-1` and setting `errno` to `EINTR`, allowing registered signal handlers to execute immediately.

---

## Technical Details

The implementation required:
* Developing a new **MINIX System Server**.
* Modifying the **System Library (libsys)** and **C Library (libc)**.
* Managing internal data structures to track observers and observed processes efficiently within the kernel/service environment.
* Ensuring robust error handling (e.g., `ESRCH` for non-existent processes).

---

## Testing & Validation

The repository includes a comprehensive testing suite used to verify the server's functionality. 

> **Note:** The test suite, including the `tst` server (a sample "clipboard" service used to trigger process-exit logic) and the automated scripts in `Tests/` and `tsrc/`, were **prepared and provided by the course instructors**. 

The testing environment simulates scenarios where data stored in a temporary server is automatically cleared upon the owner's termination, relying on the notification system implemented in this project.

## Author

* **Karol Bielaszka** - Implementation of the server and library functions.
