# Sample Printer App (C++)

This repository has been re-scaffolded as a minimal C++ command-line printer application.

Build and run (from repository root):

```bash
# create backup first (already created by the scaffold step):
cp -a /workspaces/Sample_my_printer /workspaces/Sample_my_printer_backup

# build
./build.sh

# run
./build/printer_app
```

Commands inside the app:
- `print <filename> [copies]` — queue a print job
- `list` — list queued jobs
- `help` — show help
- `exit` — quit

Notes:
- The printer driver is a simulated stub in `src/printer` that prints to stdout. Replace with a real driver or CUPS integration as needed.
