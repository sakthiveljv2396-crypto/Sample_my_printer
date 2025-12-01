// Simple informational frontend for the C++ CLI printer app.
document.addEventListener("DOMContentLoaded", () => {
  const info = document.getElementById("info");
  info.innerHTML = `
    <h2>Printer App (C++)</h2>
    <p>This repository runs a command-line printer application. Use the provided CLI to submit print jobs.</p>
    <h3>How to run</h3>
    <pre>
./build.sh
./build/printer_app
    </pre>
    <h3>In-app Commands</h3>
    <ul>
      <li><code>print &lt;filename&gt; [copies]</code> — queue a print job</li>
      <li><code>list</code> — show queued jobs</li>
      <li><code>help</code> — show help</li>
      <li><code>exit</code> — quit the app</li>
    </ul>
    <p>The frontend is informational because the current printer implementation is a CLI program. If you'd like a web UI that talks to a server, I can add a small HTTP bridge.</p>
  `;
});
