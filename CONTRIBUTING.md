# Git Workflow & Contribution Guide

Goals: `main` always runs, every change is reviewed, and the history stays easy to read.

## 1. Branches

| Branch | Purpose | Merged by |
| --- | --- | --- |
| `main` | Stable build used for submissions and demos | Team lead, from `develop` |
| `develop` | Integration branch for the whole team | Approved pull requests |
| `feat/...`, `fix/...`, `docs/...`, `refactor/...`, `art/...` | Short-lived branch for one task | The task owner |

**Never push directly to `main` or `develop`.**

Branch names: `type/short-description`, lowercase, words joined with hyphens. Examples: `feat/bomb-block`, `fix/wall-rotation`, `art/main-menu`.

## 2. Working on a task

```bash
git checkout develop
git pull                          # get the latest code
git checkout -b feat/bomb-block   # create a branch for your task
# ... make your changes and test them ...
git add .
git commit -m "feat: add 3x3 bomb block"
git push -u origin feat/bomb-block   # then open a pull request into develop
```

Before opening a pull request, bring your branch up to date:

```bash
git checkout develop && git pull
git checkout feat/bomb-block && git merge develop
```

## 3. Commit messages (Conventional Commits)

Format: `type: short description`

| Type | Use for |
| --- | --- |
| `feat` | A new feature |
| `fix` | A bug fix |
| `art` | Adding or changing images or audio |
| `docs` | Documentation only |
| `refactor` | Code changes that do not change gameplay |
| `test` | Adding or updating tests |
| `chore` | Maintenance: config, cleanup |

Example: `fix: I-piece cannot rotate next to the right wall`.

## 4. Pull requests

1. Open the pull request into `develop` and fill in the template (what changed, how to test, screenshots for UI changes).
2. Link the related task on Notion.
3. **QA (Hoàng Thanh Duy)** tests the branch and records the result in the pull request.
4. **Team lead (Trịnh Nguyễn Đông Dương)** reviews the code. At least one approval is required.
5. Merge with **Squash and merge**, then delete the branch.

Keep each pull request to a single task. Small pull requests get reviewed faster.

## 5. Definition of Done

- [ ] The game runs with no new errors.
- [ ] You have played through the part you changed.
- [ ] QA has tested it and recorded the result.
- [ ] Related docs are updated (README, GDD if the rules changed).
- [ ] The task is marked as done on Notion.

## 6. General rules

- Never commit passwords, API keys or personal files.
- Put images and audio in the right folder under `assets/` and name them as described in [docs/ART.md](docs/ART.md).
- If you hit a merge conflict you are unsure about, ask on Slack first. Do not delete other people's code.
