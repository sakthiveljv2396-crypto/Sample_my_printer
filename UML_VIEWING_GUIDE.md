# 📊 How to View UML Diagrams in VS Code

This guide shows you how to visualize the PlantUML diagrams in VS Code and understand each stage of the Sample Printer App.

---

## 🚀 Method 1: Using PlantUML Extension (RECOMMENDED)

### Step 1: Install PlantUML Extension

1. Open VS Code
2. Press `Ctrl+Shift+X` (or `Cmd+Shift+X` on Mac)
3. Search for **"PlantUML"**
4. Click **Install** on the extension by **jebbs**

   ![PlantUML Extension](https://img.shields.io/badge/Extension-PlantUML-blue)

### Step 2: View UML Diagrams

1. Open the file `UML_DIAGRAMS.md`
2. Right-click on any diagram code block
3. Select **"PlantUML: Preview"** or press `Alt+D`

   ```
   Quick Keys:
   Alt+D     → Open preview
   Alt+Shift+P → Export as PNG/SVG
   ```

### Step 3: Navigate Between Diagrams

The diagrams are in this order in `UML_DIAGRAMS.md`:

```
1. Class Diagram                    (line ~30)
2. Sequence - Job Submission        (line ~90)
3. Sequence - Job Processing        (line ~140)
4. State Machine - PrintJob         (line ~200)
5. Component Architecture           (line ~260)
6. Use Case Diagram                 (line ~330)
7. Deployment Diagram               (line ~390)
8. Activity - Job Lifecycle         (line ~460)
9. Timing - Startup Sequence        (line ~530)
10. Package Organization            (line ~600)
11. Interaction Overview            (line ~670)
12. Object Diagram - Runtime        (line ~730)
```

---

## 🎯 Method 2: VS Code Preview Panel

### Step 1: Split Screen Setup

1. Open `UML_DIAGRAMS.md` in left panel
2. Press `Ctrl+K` then `Ctrl+V` (or `Cmd+K Cmd+V` on Mac)
3. This opens the preview in the right panel

### Step 2: Navigate Using Outline

1. With `UML_DIAGRAMS.md` open, press `Ctrl+Shift+O`
2. You'll see all 12 diagram sections
3. Click any section to jump directly to that diagram

```
✓ Class Diagram
✓ Sequence Diagram - Job Submission
✓ Sequence Diagram - Job Processing
✓ State Machine Diagram - PrintJob Lifecycle
✓ Component Diagram
✓ Use Case Diagram
✓ Deployment Diagram
✓ Activity Diagram - Job Lifecycle
✓ Timing Diagram - Application Startup
✓ Package Diagram - Module Organization
✓ Interaction Overview Diagram - Command Processing
✓ Object Diagram - Runtime Instance
```

---

## 🌐 Method 3: Online PlantUML Viewer

If the extension doesn't work, use the online viewer:

1. Copy a diagram code block (from ````@startuml` to `@enduml`)
2. Go to: https://www.plantuml.com/plantuml/uml/
3. Paste the code
4. View the rendered diagram

---

## 📖 Recommended Reading Order for Understanding Each Stage

### Stage 1: Understanding the Architecture
- **Start with**: Class Diagram
- **Then see**: Component Diagram
- **Finally see**: Package Diagram

### Stage 2: Understanding Job Submission Flow
- **Start with**: Use Case Diagram (to see what users can do)
- **Then see**: Sequence Diagram - Job Submission (step-by-step flow)
- **Finally see**: State Machine (where job goes after submission)

### Stage 3: Understanding Job Processing
- **Start with**: State Machine Diagram (all possible states)
- **Then see**: Sequence Diagram - Job Processing (detailed execution)
- **Finally see**: Activity Diagram (complete workflow)

### Stage 4: Understanding System Deployment
- **Start with**: Deployment Diagram (how system is deployed)
- **Then see**: Timing Diagram (initialization sequence)
- **Finally see**: Object Diagram (runtime instances)

### Stage 5: Advanced Understanding
- **See**: Interaction Overview (command processing)
- **See**: Package Organization (code structure)

---

## 🎓 Each Diagram Explained

### 1️⃣ **Class Diagram** (Architecture Foundation)
**What it shows**: All classes and their relationships

**Key elements**:
- `Printer` class - Main driver with job queue
- `PrintJob` class - Individual job with state tracking
- `Logger` class - Centralized logging (singleton)
- `ConfigManager` class - Configuration (singleton)
- `LogLevel` enum - Log levels (DEBUG, INFO, WARNING, ERROR)
- `JobState` enum - Job states (QUEUED, PRINTING, DONE, ERROR)

**How to read**:
```
┌─────────────┐
│   Printer   │ ← Main class managing everything
├─────────────┤
│ - jobs[]    │ ← Contains multiple jobs
│ + methods   │
└─────────────┘
     ↓ "contains"
┌─────────────┐
│  PrintJob   │ ← Each job has these attributes
├─────────────┤
│ - id        │
│ - filename  │
│ - copies    │
│ - state     │
└─────────────┘
```

**Understanding**: This is the **blueprint** of the system - shows what classes exist and how they connect.

---

### 2️⃣ **Sequence Diagram - Job Submission** (Request Flow)
**What it shows**: Step-by-step flow when user submits a print job

**Sequence**:
```
User → CLI → Printer → Logger → PrintJob

1. User types: "print document.pdf 2"
2. CLI validates filename → Printer.validateFilename()
3. CLI validates copies → Printer.validateCopies()
4. CLI submits job → Printer.submitJob()
5. Printer creates PrintJob
6. Printer logs the event → Logger.info()
7. Printer returns job ID to CLI
8. CLI displays confirmation
```

**Understanding**: This shows **WHAT HAPPENS** when you run the `print` command - the exact sequence of function calls.

---

### 3️⃣ **Sequence Diagram - Job Processing** (Async Execution)
**What it shows**: How the job is processed in the background

**Sequence**:
```
Printer creates thread
  ↓
Thread changes state to PRINTING
  ↓
Thread logs "Starting job"
  ↓
Loop: For each copy
  - Log current copy
  - Sleep 1 second
  - Simulate print
  ↓
Thread changes state to DONE
  ↓
Thread logs "Completed"
  ↓
Thread exits
```

**Understanding**: This shows how jobs run **asynchronously** without blocking the CLI.

---

### 4️⃣ **State Machine Diagram** (Job Lifecycle)
**What it shows**: All possible states a job can be in and transitions

**States**:
```
[START] ↓
    QUEUED (waiting in queue)
      ↓
    PRINTING (actively printing copies)
      ↓
    DONE (all copies printed successfully)
      ↓
    [END]

Alternative path:
    QUEUED ↓
    ERROR (if validation or printing fails)
      ↓
    [END]
```

**Understanding**: This shows **WHERE A JOB CAN BE** - all 4 possible states and how to get between them.

---

### 5️⃣ **Component Diagram** (System Modules)
**What it shows**: Major components and how they interact

**Components**:
```
┌──────────────────────────────────┐
│      Sample Printer App v0.2.0   │
│                                  │
│  ┌─────────────────────────┐     │
│  │   CLI Interface         │     │ ← User input/output
│  └────────────┬────────────┘     │
│               ↓                  │
│  ┌─────────────────────────┐     │
│  │   Printer Driver        │ ← Job management
│  │  - Job Queue            │     │
│  │  - Status tracking      │     │
│  └────────────┬────────────┘     │
│               ↓                  │
│  ┌──────────────────────────────┐│
│  │   Logger System         │ ← All logging
│  │  - File output          │     │
│  │  - Console output       │     │
│  └──────────────────────────────┘│
│               ↑                  │
│  ┌─────────────────────────┐     │
│  │ ConfigManager           │ ← Settings
│  └────────────┬────────────┘     │
│               ↓                  │
│  ┌─────────────────────────┐     │
│  │  printer.conf           │ ← Configuration file
│  └─────────────────────────┘     │
└──────────────────────────────────┘
```

**Understanding**: This shows the **major building blocks** and how they communicate.

---

### 6️⃣ **Use Case Diagram** (User Capabilities)
**What it shows**: What users can do with the system

**Use Cases**:
```
User can:
  ✓ Submit Print Job
    - Filename validation
    - Copy count validation
    - Job queuing
  ✓ List Jobs
    - See all queued jobs
  ✓ Check Job Status
    - See if job is done/printing
  ✓ Get Help
    - View available commands
  ✓ Exit Application
```

**Understanding**: This shows **ALL FEATURES** from the user's perspective - what actions are possible.

---

### 7️⃣ **Deployment Diagram** (How to Run)
**What it shows**: Different environments where the app can run

**Deployment Targets**:
```
Source Code → Compile → Artifacts

Local Development:
  - CMakeLists.txt
  - build.sh
  - Run: ./build/printer_app

Docker Container:
  - Dockerfile
  - Run: docker run printer-app:latest

CI/CD Pipeline:
  - GitHub Actions
  - .github/workflows/build.yml
  - Auto-build on push
```

**Understanding**: This shows **WHERE THE APP CAN RUN** - different deployment scenarios.

---

### 8️⃣ **Activity Diagram** (Job Workflow)
**What it shows**: Complete workflow from job submission to completion

**Workflow**:
```
Start
  ↓
User submits: print document.pdf 2
  ↓
Validate filename → Valid? (Diamond)
  No → Error: Invalid filename → End
  Yes ↓
Validate copies (1-1000)? (Diamond)
  No → Error: Invalid copies → End
  Yes ↓
Create PrintJob
  ↓
Add to queue
  ↓
Log: "Job created"
  ↓
Assign job ID
  ↓
Return ID to user
  ↓
Job state = QUEUED
  ↓
User can check status
  ↓
Async thread starts
  ↓
Job state = PRINTING
  ↓
Log: "Starting job"
  ↓
For each copy:
  - Log: "Printing copy X of Y"
  - Delay 1 second
  ↓
Job state = DONE
  ↓
Log: "Job completed"
  ↓
End
```

**Understanding**: This shows the **COMPLETE PROCESS** from start to finish - all steps in order.

---

### 9️⃣ **Timing Diagram** (Performance)
**What it shows**: How long each component takes to initialize

**Timeline**:
```
Time (ms)    Main    Logger   Config   Printer
0            ▓
10                   ▓ Initializing
20                   ▓ Ready
             ▓ Waiting...
30                          ▓ Loading config
50                          ▓ Ready
             ▓ Resuming
60                                    ▓ Init
70                                    ▓ Ready
             ▓ All systems ready
100          ▓ Running
             (Total startup: ~100ms)
```

**Understanding**: This shows **PERFORMANCE** - how long initialization takes and the critical path.

---

### 🔟 **Package Diagram** (Code Organization)
**What it shows**: How source code is organized into packages

**Organization**:
```
Application Layer
  └─ CLI
    └─ main.cpp

Core Services
  ├─ Printer Module
  │  ├─ printer.h
  │  └─ printer.cpp
  ├─ Logger Module
  │  ├─ logger.h
  │  └─ logger.cpp
  └─ Config Module
    ├─ config_manager.h
    └─ config_manager.cpp

Data Models
  └─ Job Management
    └─ PrintJob (in printer.cpp)

Testing
  └─ Unit Tests
    ├─ test_printer.cpp
    └─ simple_test.h
```

**Understanding**: This shows the **FOLDER STRUCTURE** and how files are organized.

---

### 1️⃣1️⃣ **Interaction Overview** (Command Processing)
**What it shows**: How different commands are processed

**Commands**:
```
User enters command
  ↓
alt (branches based on command)
  ├─ "print file 2" → Printer.submitJob()
  ├─ "list"        → Printer.listAllJobs()
  ├─ "status 1"    → Printer.getJobStatus(1)
  ├─ "help"        → Display help text
  └─ "exit"        → Cleanup and exit
```

**Understanding**: This shows **HOW EACH COMMAND** is routed to the appropriate handler.

---

### 1️⃣2️⃣ **Object Diagram** (Runtime Snapshot)
**What it shows**: Actual objects in memory while the app is running

**Example Runtime State**:
```
printer1 (Printer instance)
  ├─ jobs = [job1, job2, job3]
  ├─ jobIdCounter = 3
  └─ Relationships:
    ├─ contains → job1, job2, job3
    ├─ uses → logger1
    └─ uses → config1

job1: PrintJob
  ├─ id = 1
  ├─ filename = "document.pdf"
  ├─ copies = 2
  ├─ state = "DONE"
  └─ errorMessage = ""

job2: PrintJob
  ├─ id = 2
  ├─ filename = "report.docx"
  ├─ copies = 1
  ├─ state = "PRINTING"
  └─ errorMessage = ""

logger1: Logger
  ├─ logLevel = "INFO"
  ├─ logFile = "printer.log"
  └─ consoleOutput = true
```

**Understanding**: This shows the **ACTUAL MEMORY STATE** at a moment in time - real instances and values.

---

## 🎯 Quick Navigation Guide

| **Understanding Goal** | **Diagrams to Read** | **Read Time** |
|---|---|---|
| Overall system structure | Class → Component → Package | 10 min |
| How to submit a job | Use Case → Sequence (Submission) | 8 min |
| How jobs are processed | State Machine → Sequence (Processing) → Activity | 12 min |
| Complete workflow | Activity Diagram | 5 min |
| System deployment | Deployment Diagram | 5 min |
| Performance characteristics | Timing Diagram | 5 min |
| Memory runtime state | Object Diagram | 5 min |
| Total Understanding | All 12 diagrams | 45 min |

---

## 💡 Tips for Understanding UML

### Reading Tips
1. **Start with Class Diagram** - understand what classes exist
2. **Follow with Sequence Diagrams** - see how classes interact
3. **Understand States** - know where objects can be
4. **See the Deployment** - understand how it runs

### Common Symbols
```
Box/Rectangle       = Class or Component
Diamond             = Decision point
Arrow               = Relationship or flow
Dotted line         = Dependency
Solid line          = Association
Circle              = Start/End
Rectangle with name = Participant
```

### Arrow Meanings
```
→  Plain arrow       = Simple relationship
◆  Filled diamond    = Composition (strong dependency)
◇  Empty diamond     = Aggregation (weak dependency)
▶  Triangle head     = Inheritance/Generalization
─→ Dashed arrow      = Uses/Depends on
```

---

## 🔧 Troubleshooting

### Extension Not Working?

1. **Reload VS Code**: `Ctrl+Shift+P` → "Reload Window"
2. **Reinstall Extension**: 
   - Uninstall PlantUML extension
   - Restart VS Code
   - Reinstall from marketplace
3. **Use Online Viewer**: https://www.plantuml.com/plantuml/uml/

### Diagram Not Rendering?

1. **Check syntax**: Each diagram is valid PlantUML
2. **Install Java**: PlantUML requires Java (for offline rendering)
3. **Use online version**: Copy-paste to https://www.plantuml.com/plantuml/uml/

### Can't Find Diagrams?

1. Open `UML_DIAGRAMS.md`
2. Press `Ctrl+Shift+O` for outline
3. Jump to any diagram section

---

## 📚 Additional Resources

- **PlantUML Docs**: http://plantuml.com
- **UML Guide**: https://www.uml-diagrams.org/
- **VS Code Extension**: jebbs.plantuml
- **Online Editor**: https://www.plantuml.com/plantuml/uml/

---

## 📝 Next Steps

1. ✅ Install PlantUML extension in VS Code
2. ✅ Open `UML_DIAGRAMS.md`
3. ✅ Press `Alt+D` on any diagram to preview
4. ✅ Use `Ctrl+Shift+O` to navigate between diagrams
5. ✅ Follow the recommended reading order above
6. ✅ Reference this guide whenever confused about a diagram

---

**Generated**: December 1, 2025  
**Project**: Sample Printer App v0.2.0  
**Status**: All 12 UML diagrams available in `UML_DIAGRAMS.md`
