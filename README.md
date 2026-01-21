[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/B1mF8qK_)
[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=22317863)
This repository supports **Keil uVision (primary)** and **VS Code + arm-none-eabi (optional)** workflows.

## Project workflow (6 steps)
Use the GitHub Issues in this repo to track each step. Each step requires a small, checkable artifact.

1. **Requirements & constraints**
2. **System design (two solutions)**
3. **Module test plan + ModuleTest.c**
4. **Feature implementation plan + task assignment**
5. **Integration + full system test (CER Evidence Pack)**
6. **Demonstration + submission**

> **Process rule:** Do not start integration until module tests pass in `ModuleTest.c`.

---

## Repository layout
- `src/` – all team-authored `.c/.h` files (Keil and GCC builds should reference this folder)
- `docs/` – step deliverables (Step1–Step6)
- `evidence/` – screenshots/logs/measurement images used in the Evidence Pack
- `.github/` – issue templates and PR template for step check-ins
- `keil/` – contains Keil project files. After clone, change the name of the project to your current one.
- `vscode/` – optional: arm-none-eabi build stubs (not required)

---

## Required deliverables by step (what to commit)
### Step 1 – Requirements & constraints
- `docs/Step1_RequirementsConstraints.md`

### Step 2 – System design (two solutions)
- `docs/Step2_SystemDesign.md`
- Include: pin map, peripherals, external components, data-flow, call graph, module list/APIs

### Step 3 – Module test plan + ModuleTest.c
- `docs/Step3_ModuleTestPlan.md`
- `src/ModuleTest.c` (test harness)
- Evidence snippets in `evidence/` (terminal screenshots or measurement images)

### Step 4 – Feature plan & task assignment
- `docs/Step4_TaskPlan.md`
- GitHub Issues/PRs for each module/feature (owner + reviewer + acceptance criteria)

### Step 5 – Integration + full system test (CER Evidence Pack)
- `docs/Step5_CER_EvidencePack.md`
- Link each claim to evidence files in `evidence/`

### Step 6 – Demo + submission
- `docs/Step6_SubmissionChecklist.md`
- Final report/video link (as instructed by the course)

---

## GitHub workflow expectations (recommended)
- Use **Issues** for each step and for each feature/bug.
- Work in **branches** (e.g., `step2-design`, `step3-moduletest`, `step5-integration`).
- Submit **Pull Requests**; get at least **one peer review** before merging.
- Keep `main` stable; merge only when tests/evidence are ready.

---

## Toolchain notes
### Keil uVision (primary)
- If a Keil project is provided, place it in `keil/` and ensure it references source files in `../src/`.
- Do **not** commit build outputs: `Objects/`, `Listings/`, `.axf`, etc. (see `.gitignore`).

### VS Code + arm-none-eabi (optional)
- If you use GCC locally, keep build outputs in `build/` (ignored by git).
- See `vscode/` for optional stubs.

---

## Academic integrity + AI tools
AI tools may be used for:
- understanding requirements, brainstorming design alternatives, drafting diagrams,
- writing test plans, improving comments/documentation.

AI tools may **not** be used to paste a complete solution. Any AI-assisted content must be:
- logged (what prompt, what was used),
- verified by tests/evidence before integration.

---

## Where to start
1) Create the Step 1 Issue: **Issues → New issue → “Step 1 – Requirements & Constraints”**  
2) Fill in the checklist, commit your `docs/Step1_...` file, and link it in the Issue.
