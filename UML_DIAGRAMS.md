# Sample Printer App - UML Diagrams

Complete UML documentation for all stages of the Software Development Lifecycle.

---

## 1. Class Diagram

Shows all classes, their attributes, methods, and relationships.

```puml
@startuml Class_Diagram
!theme plain
skinparam classBackgroundColor #FEFEFE
skinparam classBorderColor #333333
skinparam arrowColor #333333

package "Printer System" {
    class PrintJob {
        - id: int
        - filename: string
        - copies: int
        - state: string
        - errorMessage: string
        + PrintJob(id, filename, copies)
        + getState(): string
        + setState(state): void
        + getErrorMessage(): string
        + setErrorMessage(message): void
    }

    class Printer {
        - jobs: vector<PrintJob>
        - jobIdCounter: int
        {static} - instance: Printer*
        - Printer()
        + {static} getInstance(): Printer&
        + submitJob(filename, copies): int
        + getJobStatus(jobId): string
        + listAllJobs(): vector<PrintJob>
        + validateFilename(filename): bool
        + validateCopies(copies): bool
        - simulatePrint(job): void
    }

    class Logger {
        {static} - instance: Logger*
        - logLevel: LogLevel
        - logFile: ofstream
        - consoleOutput: bool
        - Logger()
        + {static} getInstance(): Logger&
        + setLogLevel(level): void
        + setLogFile(filepath): void
        + enableConsoleOutput(enable): void
        + debug(message): void
        + info(message): void
        + warning(message): void
        + error(message): void
        - log(level, message): void
        - getCurrentTimestamp(): string
    }

    class ConfigManager {
        {static} - instance: ConfigManager*
        - config: map<string, string>
        - ConfigManager()
        + {static} getInstance(): ConfigManager&
        + loadFromFile(filepath): bool
        + getString(key, default): string
        + getInt(key, default): int
        + getBool(key, default): bool
        + getConfig(): Config
    }

    enum LogLevel {
        DEBUG
        INFO
        WARNING
        ERROR
    }

    enum JobState {
        QUEUED
        PRINTING
        DONE
        ERROR
    }

    Printer "1" --> "*" PrintJob : contains
    Printer "1" --> "1" Logger : uses
    Printer "1" --> "1" ConfigManager : uses
    Logger --> LogLevel : uses
    PrintJob --> JobState : has
}

@enduml
```

---

## 2. Sequence Diagram - Job Submission

Shows the flow when a user submits a print job.

```puml
@startuml Sequence_JobSubmission
!theme plain
skinparam sequenceActorBackgroundColor #CCCCFF
skinparam sequenceActorBorderColor #333333
skinparam sequenceParticipantBackgroundColor #FFFFCC
skinparam sequenceParticipantBorderColor #333333
skinparam sequenceArrowColor #333333
skinparam sequenceLifeLineBackgroundColor #EEEEEE

actor User
participant CLI
participant Printer
participant Logger
participant PrintJob

User -> CLI: print document.pdf 2
activate CLI

CLI -> Printer: validateFilename("document.pdf")
activate Printer
Printer --> CLI: true
deactivate Printer

CLI -> Printer: validateCopies(2)
activate Printer
Printer --> CLI: true
deactivate Printer

CLI -> Printer: submitJob("document.pdf", 2)
activate Printer
Printer -> PrintJob: new PrintJob(jobId, "document.pdf", 2)
activate PrintJob
PrintJob --> Printer: job_instance
deactivate PrintJob

Printer -> Logger: info("Job #1 created: document.pdf (copies=2)")
activate Logger
Logger --> Printer: logged
deactivate Logger

Printer --> CLI: jobId=1
deactivate Printer

CLI -> Logger: info("Queued job #1 [document.pdf] copies=2")
activate Logger
Logger --> CLI: logged
deactivate Logger

CLI --> User: "Job queued successfully!"
deactivate CLI

@enduml
```

---

## 3. Sequence Diagram - Job Processing

Shows the flow when a job is processed asynchronously.

```puml
@startuml Sequence_JobProcessing
!theme plain
skinparam sequenceActorBackgroundColor #CCCCFF
skinparam sequenceActorBorderColor #333333
skinparam sequenceParticipantBackgroundColor #FFFFCC
skinparam sequenceParticipantBorderColor #333333
skinparam sequenceArrowColor #333333

participant Printer
participant JobThread
participant PrintJob
participant Logger
participant System

Printer -> JobThread: create thread (simulatePrint)
activate JobThread

JobThread -> PrintJob: setState("PRINTING")
activate PrintJob
PrintJob --> JobThread: state_updated
deactivate PrintJob

JobThread -> Logger: info("Starting job #1")
activate Logger
Logger --> JobThread: logged
deactivate Logger

loop For each copy
    JobThread -> Logger: debug("Job #1: printing copy 1 of 2")
    activate Logger
    Logger --> JobThread: logged
    deactivate Logger
    
    JobThread -> System: sleep(1 second)
    activate System
    System --> JobThread: resumed
    deactivate System
end

JobThread -> PrintJob: setState("DONE")
activate PrintJob
PrintJob --> JobThread: state_updated
deactivate PrintJob

JobThread -> Logger: info("Job #1 completed successfully")
activate Logger
Logger --> JobThread: logged
deactivate Logger

JobThread --> Printer: thread_exit
deactivate JobThread

@enduml
```

---

## 4. State Machine Diagram - PrintJob Lifecycle

Shows all possible states and transitions for a print job.

```puml
@startuml StateMachine_PrintJob
!theme plain
skinparam stateBackgroundColor #FFFFCC
skinparam stateBorderColor #333333
skinparam arrowColor #333333
skinparam stateArrowColor #333333

[*] --> QUEUED: Job submitted

QUEUED --> PRINTING: simulatePrint() starts
QUEUED --> ERROR: Validation fails

PRINTING --> DONE: All copies printed
PRINTING --> ERROR: Print operation fails

DONE --> [*]: Job completed

ERROR --> [*]: Job failed

note right of QUEUED
  Job waiting in queue
  Valid filename and copy count
  Ready for processing
end note

note right of PRINTING
  Actively printing copies
  State updated per copy
  Async thread running
end note

note right of DONE
  All copies printed
  Job successful
  Job can be listed/archived
end note

note right of ERROR
  Print operation failed
  Error message stored
  Investigation required
end note

@enduml
```

---

## 5. Component Diagram

Shows system architecture and module dependencies.

```puml
@startuml Component_Architecture
!theme plain
skinparam componentBackgroundColor #FFFFCC
skinparam componentBorderColor #333333
skinparam arrowColor #333333

package "Sample Printer Application v0.2.0" {
    component [CLI Interface] as CLI {
        port "User Input" as CLI_INPUT
        port "Output Display" as CLI_OUTPUT
    }

    component [Printer Driver] as PRINTER {
        port "Job Queue" as PRINTER_QUEUE
        port "Job Status" as PRINTER_STATUS
    }

    component [Logger System] as LOGGER {
        port "Log Messages" as LOG_INPUT
        port "File Output" as LOG_FILE
        port "Console Output" as LOG_CONSOLE
    }

    component [Configuration Manager] as CONFIG {
        port "Config File" as CONFIG_FILE
        port "Settings" as CONFIG_OUT
    }

    component [Print Job] as JOBC {
        port "Job Data" as JOB_DATA
    }
}

database "printer.log" as LOGDB
database "printer.conf" as CONFDB
database "System Stdout" as STDOUT

CLI_INPUT --> CLI: user commands
CLI --> PRINTER: job requests
PRINTER --> PRINTER_QUEUE: queue operations
PRINTER --> LOGGER: log events
LOGGER --> LOG_FILE: write logs
LOGGER --> LOG_CONSOLE: display output
LOG_FILE -.-> LOGDB
LOG_CONSOLE -.-> STDOUT
PRINTER --> PRINTER_STATUS: status queries
PRINTER --> JOBC: manage jobs
PRINTER --> CONFIG: read config
CONFIG --> CONFIG_FILE: load settings
CONFIG_FILE -.-> CONFDB
CLI --> CLI_OUTPUT: display results

@enduml
```

---

## 6. Use Case Diagram

Shows user interactions and system capabilities.

```puml
@startuml UseCase_Diagram
!theme plain
skinparam actorBackgroundColor #CCCCFF
skinparam actorBorderColor #333333
skinparam usecaseBackgroundColor #FFFFCC
skinparam usecaseBorderColor #333333
skinparam arrowColor #333333

left to right direction

actor User
actor Admin
actor Logger as "Audit Logger"

package "Printer System" {
    usecase "Submit Print Job" as UC1
    usecase "Validate Input" as UC2
    usecase "Queue Job" as UC3
    usecase "List Jobs" as UC4
    usecase "Check Job Status" as UC5
    usecase "Process Job" as UC6
    usecase "Log Events" as UC7
    usecase "Configure System" as UC8
    usecase "View Help" as UC9
    usecase "Exit Application" as UC10
}

User --> UC1: submit print
User --> UC4: view queue
User --> UC5: check status
User --> UC9: get help
User --> UC10: quit

UC1 --> UC2: includes
UC2 --> UC3: includes
UC3 --> UC6: includes
UC6 --> UC7: includes

Admin --> UC8: set config
Admin --> UC7: monitor logs

Logger --> UC7: audit trail

@enduml
```

---

## 7. Deployment Diagram

Shows how the application is deployed and executed.

```puml
@startuml Deployment_Diagram
!theme plain
skinparam nodeBackgroundColor #FFFFCC
skinparam nodeBorderColor #333333
skinparam arrowColor #333333

artifact "Source Code" as SRC {
    file "main.cpp"
    file "printer.h/cpp"
    file "logger.h/cpp"
    file "config_manager.h/cpp"
}

artifact "Build Artifacts" as BUILD {
    file "printer_app (executable)"
    file "printer_tests (executable)"
}

node "Local Development" as LOCAL {
    artifact "Build System" as LOCALBUILD {
        file "CMakeLists.txt"
        file "build.sh"
    }
    artifact "Runtime Environment" as RUNTIME {
        file "printer.log"
        file "printer.conf"
    }
}

node "Docker Container" as DOCKER {
    artifact "Container Image" as IMAGE {
        file "Dockerfile"
        file "Base: Linux"
    }
    artifact "Container Runtime" as CRUNTIME {
        file "App Instance"
        file "Logs Volume"
        file "Config Volume"
    }
}

node "CI/CD Pipeline" as CI {
    artifact "GitHub Actions" as GHA {
        file ".github/workflows/build.yml"
    }
}

SRC --> BUILD: compile
BUILD --> LOCALBUILD: use cmake
LOCALBUILD --> RUNTIME: run
BUILD --> IMAGE: docker build
IMAGE --> CRUNTIME: docker run
BUILD --> GHA: trigger
GHA --> BUILD: automated build

@enduml
```

---

## 8. Activity Diagram - Job Lifecycle

Shows the workflow from job submission to completion.

```puml
@startuml Activity_JobLifecycle
!theme plain
skinparam activityBackgroundColor #FFFFCC
skinparam activityBorderColor #333333
skinparam arrowColor #333333
skinparam decisionBackgroundColor #FFCCCC
skinparam decisionBorderColor #333333

start
:User submits print job
("print filename.pdf copies");
:Validate filename;
decision "Valid filename?" as VALID_NAME
VALID_NAME -down-> [No] :Error: Invalid filename;
VALID_NAME -right-> [Yes] :Continue;
:Validate copy count;
decision "Valid copies (1-1000)?" as VALID_COPIES
VALID_COPIES -down-> [No] :Error: Invalid copies;
VALID_COPIES -right-> [Yes] :Create PrintJob;
:Add job to queue;
:Log: "Job created";
:Assign unique job ID;
:Return job ID to user;
:Job enters QUEUED state;
:User can check status;
:Async thread starts;
:Job state → PRINTING;
:Log: "Starting job";
repeat
    :Print one copy;
    :Log: "Printing copy X of Y";
    :Delay 1 second;
repeat while (More copies to print?)
:All copies printed;
:Job state → DONE;
:Log: "Job completed";
:Job removed from active queue;
end

@enduml
```

---

## 9. Timing Diagram - Application Startup

Shows the timing sequence during application initialization.

```puml
@startuml Timing_Startup
!theme plain
skinparam timingBackgroundColor #FFFFCC
skinparam timingBorderColor #333333

robust "Application Startup"
    concise "Main Thread" as MAIN
    concise "Logger" as LOG
    concise "ConfigManager" as CONF
    concise "Printer" as PRINTER

MAIN is Initializing

@10
LOG is Initializing
MAIN is Waiting

@20
LOG is Ready
MAIN is Resuming

@30
CONF is Loading
MAIN is Waiting

@50
CONF is Ready
MAIN is Resuming

@60
PRINTER is Initializing
MAIN is Waiting

@70
PRINTER is Ready
MAIN is Running

@100
MAIN is Idle

note right of MAIN
    Total startup time: ~100ms
    Critical path: Main thread
end note

note right of LOG
    Initialization: 10-20ms
    Singleton creation
end note

note right of CONF
    Config load: 20-50ms
    Depends on file I/O
end note

note right of PRINTER
    Init time: 10-70ms
    Creates job queue
end note

@enduml
```

---

## 10. Package Diagram - Module Organization

Shows the logical organization of the codebase.

```puml
@startuml Package_Organization
!theme plain
skinparam packageBackgroundColor #FFFFCC
skinparam packageBorderColor #333333
skinparam arrowColor #333333

package "Application Layer" {
    package "CLI" {
        file "main.cpp"
    }
}

package "Core Services" {
    package "Printer Module" {
        file "printer.h"
        file "printer.cpp"
    }

    package "Logger Module" {
        file "logger.h"
        file "logger.cpp"
    }

    package "Configuration Module" {
        file "config_manager.h"
        file "config_manager.cpp"
    }
}

package "Data Models" {
    package "Job Management" {
        file "PrintJob (embedded in printer.cpp)"
    }
}

package "Testing" {
    package "Unit Tests" {
        file "test_printer.cpp"
        file "simple_test.h"
    }
}

package "Build & Deployment" {
    file "CMakeLists.txt"
    file "build.sh"
    file "Dockerfile"
}

package "Configuration" {
    file "printer.conf"
}

CLI --> "Printer Module": submits jobs
CLI --> "Logger Module": logs events
"Printer Module" --> "Logger Module": logging
"Printer Module" --> "Configuration Module": settings
"Unit Tests" --> "Printer Module": tests

@enduml
```

---

## 11. Interaction Overview Diagram - Command Processing

Shows how different user commands are processed.

```puml
@startuml InteractionOverview_Commands
!theme plain
skinparam interactionBackgroundColor #FFFFCC
skinparam interactionBorderColor #333333
skinparam arrowColor #333333

participant CLI
participant Printer
participant Logger

ref over CLI, Printer, Logger
  User enters "print document.pdf 2"
end

alt Command == "print"
    CLI -> Printer: submitJob()
    Printer -> Logger: info()
    Printer --> CLI: return jobId
else Command == "list"
    CLI -> Printer: listAllJobs()
    Printer --> CLI: return jobs vector
else Command == "status"
    CLI -> Printer: getJobStatus(jobId)
    Printer --> CLI: return status
else Command == "help"
    CLI --> CLI: display help
else Command == "exit"
    CLI --> CLI: cleanup
    CLI --> CLI: exit
else Unknown Command
    CLI --> CLI: show error
end

@enduml
```

---

## 12. Object Diagram - Runtime Instance

Shows actual object instances at runtime.

```puml
@startuml Object_Diagram
!theme plain
skinparam objectBackgroundColor #FFFFCC
skinparam objectBorderColor #333333
skinparam arrowColor #333333

object printer1 : Printer {
    jobs = [job1, job2, job3]
    jobIdCounter = 3
}

object job1 : PrintJob {
    id = 1
    filename = "document.pdf"
    copies = 2
    state = "DONE"
    errorMessage = ""
}

object job2 : PrintJob {
    id = 2
    filename = "report.docx"
    copies = 1
    state = "PRINTING"
    errorMessage = ""
}

object job3 : PrintJob {
    id = 3
    filename = "image.png"
    copies = 5
    state = "QUEUED"
    errorMessage = ""
}

object logger1 : Logger {
    logLevel = "INFO"
    logFile = "printer.log"
    consoleOutput = true
}

object config1 : ConfigManager {
    config = {logLevel: "INFO", maxQueueSize: 100}
}

printer1 -- job1: contains
printer1 -- job2: contains
printer1 -- job3: contains
printer1 -- logger1: uses
printer1 -- config1: uses

@enduml
```

---

## Diagram Legend

### Symbols Used:

- **Classes**: Templates with attributes and methods
- **Actors**: Users and external systems
- **Components**: Logical modules/services
- **Nodes**: Physical/deployment targets
- **States**: Job lifecycle stages
- **Messages**: Communication between objects
- **Arrows**: Relationships and flow direction
- **Decision Points**: Conditional logic (Diamond shapes)
- **Parallel Flows**: Concurrent operations

### Color Coding:

- **Yellow**: Primary elements (classes, components)
- **Blue**: Actors/Users
- **Red**: Decisions/Errors
- **Gray**: Notes and comments

---

## How to Use These Diagrams

1. **Class Diagram**: Understand the object model and relationships
2. **Sequence Diagrams**: Trace execution flow for job submission and processing
3. **State Machine**: See all possible job states and transitions
4. **Component Diagram**: Understand system architecture and dependencies
5. **Use Case Diagram**: Identify system capabilities from user perspective
6. **Deployment Diagram**: See how the system is deployed in different environments
7. **Activity Diagram**: Follow the business process flow
8. **Timing Diagram**: Understand performance and initialization timing
9. **Package Diagram**: Organize understanding of code structure
10. **Interaction Overview**: See how different commands are handled
11. **Object Diagram**: See actual runtime instances
12. **This Legend**: Reference for all diagram elements

---

## References

- PlantUML Documentation: http://plantuml.com
- UML 2.5 Specification
- Sample Printer App v0.2.0 Source Code
- SDLC_DOCUMENTATION.md for architectural details

---

**Generated**: December 1, 2025  
**Version**: 0.2.0  
**Status**: Production Ready
