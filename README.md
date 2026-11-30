# P44 — Gym Membership & Trainer Allocation (C++)

A small **C++ console application** for a gym that enrolls members, assigns trainers, cancels and renews memberships, and prints a final status report.

The whole program lives in one file: `main.cpp`.

It is built for learning these five core ideas:

1. Constructors
2. Inheritance
3. Static members
4. Vectors (arrays) of objects
5. Exception handling

---

## What the program does

1. Creates a `Gym` and three `Trainer` objects with different specializations.
2. Creates three members: `BasicMember`, `PremiumMember`, and `PTMember`.
3. Enrolls them — this increments the shared static `activeMemberCount`.
4. Assigns trainers. One assignment deliberately fails because the trainer is at maximum client load.
5. Cancels one membership — the static count goes down.
6. Tries to assign a trainer to the cancelled member — this fails with `ExpiredMembershipException`.
7. Renews another membership and reactivates the cancelled one — the static count goes back up.
8. Prints the final status of all members and trainers.

---

## Files in this folder

| File | Description |
| --- | --- |
| `main.cpp` | Complete C++ program. All classes are defined in this one file. |
| `build.bat` | One-click build + run on Windows (compiles, runs, waits for a key press). |
| `README.md` | These instructions. |
| `main.exe` | Compiled program (generated when you build `main.cpp`; safe to delete and rebuild). |
| `.vscode/` | VS Code build task (`-std=c++17`) and a ready-made run configuration for F5. |

---

## How to compile and run

Requires a C++17 compiler (g++/MinGW or MSVC).

### g++ / MinGW

```bash
g++ -std=c++17 main.cpp -o main.exe
main.exe
```

On Windows you can also just double-click **`build.bat`** — it compiles, runs, and
keeps the window open. `-std=c++17` matters: without it an old compiler defaults to
C++98 and fails on `std::move`, `std::to_string` and `override`.

### MSVC

```bat
cl /EHsc main.cpp
main.exe
```

The code was verified with `g++ -std=c++17 -Wall -Wextra main.cpp -o main.exe` and produced no warnings.

---

## Class structure

| Class | Role |
| --- | --- |
| `Member` | Base class: `memberId`, `name`, `membershipFee`, `validityInMonths`, `isActive`, plus `static int activeMemberCount`. Has `cancelMembership()` and `renewMembership(int)`. |
| `BasicMember` | Extends `Member`; calls the base constructor with fee `$999` and validity `6` months. |
| `PremiumMember` | Extends `Member`; calls the base constructor with fee `$2499` and validity `12` months. |
| `PTMember` | Extends `Member` (personal training); calls the base constructor with fee `$4999` and validity `3` months. |
| `Trainer` | `trainerId`, `name`, `specialization`, `maxClientLoad`, `currentClientLoad`. `assignMember()` throws `TrainerOverloadException` when full. |
| `Gym` | Holds vectors of members and trainers; provides `enrollMember`, `assignTrainer`, `cancelMembership`, `renewMembership`, and `printFinalStatus`. |
| `TrainerOverloadException` | Custom exception (from `std::runtime_error`) thrown when a trainer already has `maxClientLoad` clients. |
| `ExpiredMembershipException` | Custom exception (from `std::runtime_error`) thrown when an action is attempted on an inactive/invalid membership. |

---

## Concept map — where to look in `main.cpp`

| Concept | Where it appears |
| --- | --- |
| Constructor | `Member(...)`, derived constructors, `Trainer(...)`, `Gym` |
| Inheritance | `: public Member` in `BasicMember`, `PremiumMember`, `PTMember` |
| Calling the base constructor | Base constructor in each derived class's initializer list, e.g. `Member(id, name, 999.0, 6)` |
| Overriding | `virtual std::string getMemberType() const` in `Member` with `override` in derived classes |
| Static member | `static int activeMemberCount;` declared in `Member` and defined once as `int Member::activeMemberCount = 0;` |
| Array of objects | `std::vector<Member*> members;` and `std::vector<Trainer*> trainers;` inside `Gym` |
| Custom exception | Classes deriving from `std::runtime_error` |
| Throwing | `throw TrainerOverloadException(...)` and `throw ExpiredMembershipException(...)` |
| Catching | `try` / `catch (const TrainerOverloadException& e)` in `assignSafely()` |

---

## Membership rules used here

- **Enroll:** adds the member to the gym and increments `activeMemberCount` if the membership is valid.
- **Cancel:** sets `isActive = false` and decrements `activeMemberCount`.
- **Renew:** adds months to the validity. If the membership was inactive, it becomes active again and the counter is incremented again.
- **Assign trainer:** rejected with `ExpiredMembershipException` if the member is inactive, and with `TrainerOverloadException` if the trainer is already at maximum load.
- Renewal is intentionally allowed on inactive memberships — that is how a cancelled member is reactivated.

---

## Sample console output (verified)

```text
==========================================
 Gym Membership & Trainer Allocation P44 
==========================================

Registered trainers:
  T01   | Alice  | Cardio         | 0/2   | None
  T02   | Bob    | Weightlifting  | 0/1   | None
  T03   | Carol  | Yoga           | 0/2   | None

Enrolling members:
  [Enrolled] Riya (Basic)
  [Enrolled] Kabir (Premium)
  [Enrolled] Asha (PT)
Active member count after enrollment: 3

Trainer assignments:
  [Assigned] Asha -> Bob (Weightlifting)
  [Assign failed] Bob (T02) already has 1/1 clients.
  [Assigned] Kabir -> Alice (Cardio)

Cancellation:
  [Cancelled] Membership of Riya cancelled.
Active member count after cancellation: 2

Action on an inactive membership:
  [Assign failed] Member Riya (M100) has an expired/inactive membership.

Renewals:
  [Renewed] Kabir renewed for 6 month(s). Total validity: 18 month(s).
  [Renewed] Riya renewed for 3 month(s). Total validity: 9 month(s).
             Membership reactivated and counted again.
Active member count after renewals: 3

================ FINAL STATUS ================
Members:
  ID    | Name   | Type    | Fee($)   | Validity    | Active | Trainer
  -----+------+-------+--------+-----------+-----+-------
  M100  | Riya   | Basic   | $999     | 9 month(s)  | Yes   | None
  M200  | Kabir  | Premium | $2499    | 18 month(s) | Yes   | Alice
  M300  | Asha   | PT      | $4999    | 3 month(s)  | Yes   | Bob

Trainers:
  ID    | Name   | Specialization | Load  | Clients
  -----+------+--------------+-----+--------
  T01   | Alice  | Cardio         | 1/2   | [Kabir]
  T02   | Bob    | Weightlifting  | 1/1   | [Asha]
  T03   | Carol  | Yoga           | 0/2   | None
=============================================
```

---

## Good practice notes

- The gym stores **pointers** to members rather than `std::vector<Member>` by value. Storing derived objects by value would *slice* them into plain `Member` objects and lose `Basic`/`Premium`/`PT` behaviour. The objects themselves live in `main()`, so their lifetime is clear and no `new`/`delete` is needed.
- `Member` has a `virtual` destructor because it is used as a polymorphic base class.
- Both custom exceptions derive from `std::exception` (through `std::runtime_error`), so they must be handled explicitly with `try`/`catch`.
- If you later want the gym to own the objects, replace the raw pointers with `std::unique_ptr<Member>` / `std::make_unique<...>`.

### Ideas to extend the project

- Add a fourth membership type with its own fee and validity.
- Let a member switch trainers (requires decrementing the old trainer's load).
- Search or list members by specialization or active status.
- Read members and trainers from a text file instead of hard-coding them in `main`.
