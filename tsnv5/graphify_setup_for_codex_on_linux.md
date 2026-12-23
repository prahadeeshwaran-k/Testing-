# Graphify Setup for Codex on Linux

A complete guide to installing **Graphify** (`graphifyy`) on Linux and configuring it as a knowledge-graph skill for **OpenAI Codex** (CLI and Desktop). Graphify uses local `tree-sitter` AST parsing to map your codebase, docs, and schemas into a queryable graph so Codex can traverse dependencies without grepping through raw files.

---

## Prerequisites

Before installing Graphify, ensure your Linux environment meets the following requirements:

- **Python 3.11.5 – 3.14** (`python3 --version`)
- **uv** or **pipx** (recommended for isolated CLI tool installation)
- **OpenAI Codex** installed and authenticated (`codex --version`)
- **Git** (`git --version`)

### Install System Prerequisites (if missing)

**Ubuntu / Debian:**
```bash
sudo apt update
sudo apt install -y python3 python3-venv curl git
curl -LsSf https://astral.sh/uv/install.sh | sh
```

**Fedora / RHEL:**
```bash
sudo dnf install -y python3 curl git
curl -LsSf https://astral.sh/uv/install.sh | sh
```

**Arch Linux:**
```bash
sudo pacman -S --noconfirm python uv git
```

*(Restart your terminal or run `source ~/.bashrc` / `source ~/.zshrc` so `uv` is available on your `PATH`.)*

---

## 1. Install the Graphify CLI

> **Important:** The official PyPI package is named **`graphifyy`** (with a double `y`), while the installed CLI command is **`graphify`**.

Install using `uv` (recommended):
```bash
uv tool install graphifyy
```

Or using `pipx`:
```bash
pipx install graphifyy
```

Verify the installation:
```bash
graphify --help
```

*(Optional)* Install extras if your repository relies on specific infrastructure formats (e.g., Terraform):
```bash
uv tool install "graphifyy[terraform]"
```

---

## 2. Configure Graphify for Codex

### Global Setup (User Profile)
Register the Graphify skill globally for Codex:
```bash
graphify install --platform codex
```

### Project-Scoped Setup (Single Repository)
If you only want Graphify enabled inside a specific repository:
```bash
cd /path/to/your/project
graphify install --project --platform codex
```

### Enable Parallel Extraction in Codex Config
Codex requires multi-agent support enabled to run parallel extraction passes smoothly. Open `~/.codex/config.toml` and ensure `multi_agent = true` is set under `[features]`:

```toml
[features]
multi_agent = true
```

---

## 3. Build & Query Your Codebase Graph

1. **Navigate to your repository and start Codex:**
   ```bash
   cd /path/to/your/project
   codex
   ```

2. **Invoke the Graphify skill inside Codex:**
   > **Note:** Unlike Claude Code or Gemini CLI (which use `/graphify`), Codex invokes skills with a `$` prefix.

   Inside your Codex prompt, run:
   ```text
   $graphify .
   ```

3. **Inspect Generated Artifacts:**
   Graphify creates a `graphify-out/` directory in your project root containing:
   - `graph.html` — Interactive browser-based visual graph (open via `xdg-open graphify-out/graph.html`).
   - `GRAPH_REPORT.md` — Architectural highlights, key subsystems, and suggested exploration questions.
   - `graph.json` — Persistent knowledge graph that Codex queries automatically in future sessions.

4. **Query from the CLI (Optional):**
   You can also query the graph directly from your Linux terminal:
   ```bash
   graphify query "how does authentication connect to the database?"
   graphify path AuthService UserRepository
   ```

---

## Team Workflow Tip

Commit `graphify-out/graph.json` and `graphify-out/GRAPH_REPORT.md` to Git so teammates and fresh Codex sessions immediately inherit the architecture map without rebuilding from scratch.

---

## Troubleshooting

- **`graphify: command not found` after installation:**
  Ensure `~/.local/bin` is in your `PATH`:
  ```bash
  export PATH="$HOME/.local/bin:$PATH"
  ```
- **Codex does not recognize `$graphify`:**
  Re-run `graphify install --platform codex` and verify that `~/.codex/config.toml` contains `multi_agent = true` under `[features]`.
- **Upgrading Graphify:**
  ```bash
  uv tool upgrade graphifyy
  graphify install --platform codex
  ```