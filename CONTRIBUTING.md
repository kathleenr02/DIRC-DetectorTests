# Contributing to DIRC Detector Tests

This guide will help you contribute effectively to our detector testing and analysis workflow.
At this point it is assumed you have already cloned the repository and your environment has username and email assigned to git. 

To check your current git config:
```bash
git config list
```
You will also see information about the current git repository if relevant for the current directory.


If not please configure using the following:
```bash
git config --global user.name "[firstname lastname]"
git config --global user.email "[valid email]"

git clone https://github.com/NHPGlasgow/DIRC-DetectorTests
```

## Table of Contents
- [How to Report Issues](#how-to-report-issues)
- [Issue Labels](#issue-labels)
- [Branching Strategy](#branching-strategy)
- [Commit Message Guidelines](#commit-message-guidelines)
- [Pull Request Process](#pull-request-process)
- [Code Review Requirements](#code-review-requirements)
- [Analysis Notebook Best Practices](#analysis-notebook-best-practices)
- [Test Data Handling](#test-data-handling)
- [Documentation Standards](#documentation-standards)

## How to Report Issues

We are implementing GitHub Issues to track tasks, bugs, test planning, and documentation improvements. Before creating a new issue, please search existing issues.

### Issue Types

**1. Hardware Test**
- Planning a new detector test
- Requesting specific measurements
- Hardware setup modifications

**Template**:
```markdown
## Test Description
Brief description of the test to be performed

## Detector
- Model: [e.g., Photek MCP]
- Serial Number: [S/N]
- Previous tests: [Links to related issues]

## Test Parameters
- HV range: [e.g., 1500-2000 V]
- Scan type: [Position scan, gain curve, etc.]
- Expected duration: [hours]

## Success Criteria
- [ ] Criterion 1
- [ ] Criterion 2

## Safety Considerations
Any special safety considerations for this test

## Additional Context
Any other relevant information
```

**2. Data Analysis**
- Request for data analysis
- Questions about analysis methods
- Issues with analysis notebooks

**Template**:
```markdown
## Dataset
- Date collected: [YYYY-MM-DD]
- Test type: [Position scan, gain curve, etc.]
- Data location: [path or link]

## Analysis Requested
Description of desired analysis or plots

## Questions/Issues
Specific questions or problems encountered

## Expected Output
What you expect to see or calculate

## Additional Context
Any relevant background or previous results
```

**3. Bug Report** 🐛
- Software/script errors
- Unexpected behavior in notebooks
- Data acquisition issues

**Template**:
```markdown
## Description
Clear description of the bug

## To Reproduce
Steps to reproduce the behavior:
1. Go to '...'
2. Run '...'
3. See error

## Expected Behavior
What you expected to happen

## Actual Behavior
What actually happened

## Environment
- OS: [e.g., Ubuntu 22.04, Windows 11, macOS 13]
- Computer: [e.g. np-test, npc1, np-tau, home-machine]
- Python version: [e.g., 3.10.5]
- Notebook/script: [e.g., LaserScan.ipynb]
- Error message: [full error traceback if applicable]

## Additional Context
Screenshots, data files, or other relevant information
```

**4. Documentation** 📝
- Documentation improvements
- Missing documentation
- Clarification needed

**Template**:
```markdown
## Documentation Issue
What documentation is missing, unclear, or incorrect

## Current State
Link to current documentation (if exists)

## Proposed Improvement
How the documentation should be improved

## Affected Users
Who would benefit from this improvement
```

**5. Feature Request** ✨
- New analysis capabilities
- Workflow improvements
- Tool additions

**Template**:
```markdown
## Feature Description
Clear description of the proposed feature

## Use Case
Why is this feature needed? What problem does it solve?

## Proposed Implementation
If you have ideas on how to implement this

## Alternatives Considered
Other approaches you've considered

## Additional Context
Any other relevant information
```

## Issue Labels

Use labels to categorize and prioritize issues. You can apply multiple labels to an issue.

### Priority Labels

| Label | Description | Use When |
|-------|-------------|----------|
| `priority: critical` 🔴 | Urgent, blocks work | Safety issues, data loss risk, broken equipment |
| `priority: high` 🟠 | Important, needed soon | Upcoming tests, analysis deadlines |
| `priority: medium` 🟡 | Normal priority | General improvements, planned tests |
| `priority: low` 🟢 | Nice to have | Future enhancements, documentation polish |

### Type Labels

| Label | Description |
|-------|-------------|
| `type: hardware-test` | Detector testing tasks |
| `type: analysis` | Data analysis work |
| `type: bug` 🐛 | Something isn't working |
| `type: documentation` | Documentation improvements |
| `type: feature` | New feature or capability |
| `type: maintenance` | Routine maintenance, calibration |
| `type: question` | Questions or clarifications |

### Status Labels

| Label | Description |
|-------|-------------|
| `status: planned` | Approved, not yet started |
| `status: in-progress` | Currently being worked on |
| `status: on-hold` | Paused, waiting for something |
| `status: needs-review` | Ready for review |
| `status: completed` | Done and verified |

### Component Labels

| Label | Description |
|-------|-------------|
| `component: mcp-pmt` | MCP-PMT detector specific |
| `component: digitizer` | CAEN digitizer issues |
| `component: laser` | Laser system |
| `component: stage` | XY translation stage |
| `component: notebook` | Jupyter notebooks |
| `component: scripts` | Bash/Python scripts |
| `component: docs` | Documentation files |

### Example Label Combinations

- **Urgent hardware issue**: `priority: critical`, `type: bug`, `component: mcp-pmt`
- **Planned test**: `priority: medium`, `type: hardware-test`, `status: planned`, `component: mcp-pmt`
- **Analysis task**: `priority: high`, `type: analysis`, `status: in-progress`, `component: notebook`
- **Documentation gap**: `priority: low`, `type: documentation`, `component: docs`

## Branching Strategy

We use a structured branching workflow to keep the repository organized.

### Branch Types

```
main
  └── dev
       ├── feature/description
       ├── test/detector-name-test-type
       ├── bugfix/issue-description
       └── docs/documentation-topic
```

**Branch Descriptions**:

| Branch Type | Naming Convention | Purpose | Merges To |
|-------------|-------------------|---------|-----------|
| `main` | `main` | Production-ready code and docs | N/A (protected) |
| `dev` | `dev` | Integration branch for development | `main` |
| `feature/*` | `feature/short-description` | New features or capabilities | `dev` |
| `test/*` | `test/detector-testtype-date` | Test-specific branches | `dev` |
| `bugfix/*` | `bugfix/issue-description` | Bug fixes | `dev` |
| `docs/*` | `docs/topic-name` | Documentation updates | `dev` |

### Branch Creation Workflow

**1. Create a new branch**:

Always branch from `dev`:
```bash
# Update your local dev branch
git checkout dev
git pull origin dev

# Create and switch to new branch
git checkout -b feature/my-feature-name

# Or for test branch
git checkout -b test/mcp-a-position-scan-20260115
```

**2. Branch naming examples**:

Good branch names:
- `feature/gain-curve-fitting`
- `test/mcp-b-laser-scan-20260120`
- `bugfix/baseline-correction-error`
- `docs/hardware-setup-guide`
- `feature/automated-data-export`

Poor branch names (avoid):
- `fix` (not descriptive)
- `my-branch` (not descriptive)
- `john-work` (use feature type instead)

**3. Work on your branch**:
```bash
# Make changes
git add <files>
git commit -m "Descriptive commit message"

# Push to GitHub
git push origin <branch-name>
```

**4. Keep branch updated**:
```bash
# Periodically merge dev into your branch
git checkout <your-branch>
git merge dev

# Or rebase (if comfortable with rebasing)
git rebase dev
```

## Commit Message Guidelines

Good commit messages help others understand what changed and why.

### Commit Message Format

```
<type>: <short summary> (max 50 chars)

<optional detailed description>

<optional footer: issue references, breaking changes>
```

### Commit Types

- `feat:` - New feature or capability
- `fix:` - Bug fix
- `docs:` - Documentation changes
- `style:` - Code style, formatting (no functional change)
- `refactor:` - Code refactoring (no functional change)
- `test:` - Adding or updating tests
- `data:` - Data collection or processing
- `chore:` - Maintenance, dependencies, config

### Examples

**Good commit messages**:
```
feat: add adaptive integration window to LaserScan notebook

Implemented automatic pulse window detection based on threshold
fraction. This eliminates the need to manually set integration 
windows for different detectors.

Closes #42
```

```
fix: correct baseline calculation in gain curve analysis

Fixed bug where baseline window included pulse tail, causing
incorrect charge measurements at low HV.

Fixes #38
```

```
docs: add troubleshooting section to hardware setup guide

Added common issues and solutions for digitizer, stage, and 
HV supply problems.
```

```
data: MCP-A position scan 2026-01-15

Completed 25x25 position scan at 2mm step size.
HV: 1800V, Events/pos: 5000
Data saved to data/2026-01-15_MCP-A_PositionScan/
```

**Poor commit messages** (avoid):
```
Update file          # What was updated? Why?
Fixed stuff          # What was fixed?
WIP                  # Work in progress - commit when complete
asdf                 # Not descriptive
Changes              # Too vague
```

### Commit Best Practices

- **Commit early and often**: Small, focused commits are easier to review
- **One logical change per commit**: Don't mix unrelated changes
- **Test before committing**: Ensure code runs without errors
- **Write in imperative mood**: "Add feature" not "Added feature"
- **Reference issues**: Use `Fixes #123` or `Closes #123` in commit message

## Pull Request Process

When your work is ready to merge, create a pull request (PR).

### Creating a Pull Request

**1. Ensure your branch is ready**:
- [ ] All commits follow commit message guidelines
- [ ] Code runs without errors
- [ ] Notebooks have outputs cleared (or meaningful outputs included)
- [ ] Documentation is updated if needed
- [ ] No large binary files committed (unless intentional)

**2. Create PR on GitHub**:
- Navigate to repository on GitHub
- Click "Pull requests" → "New pull request"
- Base branch: `dev` (usually)
- Compare branch: your feature/test/bugfix branch
- Fill in PR template (see below)

**3. PR Title Format**:
```
[Type] Brief description of changes
```

Examples:
- `[Feature] Add multi-detector comparison notebook`
- `[Test] MCP-A position scan results Jan 2026`
- `[Fix] Correct waveform loading in LaserScan`
- `[Docs] Update test procedures with safety checks`

**4. PR Description Template**:
```markdown
## Description
Brief description of what this PR does

## Type of Change
- [ ] New feature
- [ ] Bug fix
- [ ] Documentation
- [ ] Test results
- [ ] Refactoring

## Related Issues
Closes #123
Related to #456

## Changes Made
- Change 1
- Change 2
- Change 3

## Testing Done
How you verified these changes work

## Checklist
- [ ] Code follows repository style guidelines
- [ ] Documentation updated (if needed)
- [ ] Notebooks run without errors
- [ ] Commit messages are descriptive
- [ ] No unintended files committed

## Screenshots (if applicable)
Add screenshots of plots, results, or UI changes

## Additional Notes
Any other context or information
```

### PR Review Process

**All PRs require**:
- At least **one approval** from a team member
- No unresolved comments
- Passing checks (if CI/CD is set up)

**Reviewers should check**:
- Code quality and clarity
- Documentation completeness
- Data/results make sense
- No sensitive data committed
- Appropriate file sizes

**Addressing review comments**:
1. Make requested changes
2. Commit with message: `fix: address review comments`
3. Reply to comments explaining changes
4. Request re-review

**Merging**:
- Only merge after approval
- Use "Squash and merge" for feature branches (cleaner history)
- Use "Merge commit" for test branches (preserve detailed history)
- Delete branch after merge (keeps repository clean)

## Code Review Requirements

### What to Review

**Code/Scripts**:
- [ ] Clear variable names
- [ ] Comments explain complex logic
- [ ] No hard-coded paths (use relative paths)
- [ ] Error handling for file I/O
- [ ] No credentials or sensitive data

**Notebooks**:
- [ ] Markdown cells explain each step
- [ ] Code cells are organized logically
- [ ] Outputs are meaningful (or cleared if very large)
- [ ] Plots have labels, titles, units
- [ ] Parameters are configurable (not buried in code)

**Documentation**:
- [ ] Clear and concise
- [ ] No typos or grammatical errors
- [ ] Links work correctly
- [ ] Examples are accurate
- [ ] Up-to-date with code

**Data/Results**:
- [ ] Results make physical sense
- [ ] Methodology is documented
- [ ] Data quality is addressed
- [ ] Appropriate file formats used

### Providing Feedback

**Be constructive**:
- ✅ "Consider using a relative path here so it works on all systems"
- ❌ "This is wrong"

**Be specific**:
- ✅ "This integration window might miss the pulse tail. Try extending by 20 samples."
- ❌ "This doesn't look right"

**Acknowledge good work**:
- "Nice visualization!"
- "Good catch on that edge case"

## Analysis Notebook Best Practices

Jupyter notebooks are central to our workflow. Follow these practices for maintainable, reproducible analyses.

### Notebook Organization

**1. Header cell** (Markdown):
```markdown
# [Notebook Title]

**Purpose**: What this notebook does

**Input Data**: Description and location of required data

**Output**: What this produces

**Author**: Your name
**Date**: YYYY-MM-DD
**Last Modified**: YYYY-MM-DD
```

**2. Imports** (Code):
```python
# Standard library
import os
import glob
from pathlib import Path

# Third-party
import numpy as np
import matplotlib.pyplot as plt
from scipy import signal, optimize

# Local modules (if any)
# import custom_module
```

**3. Configuration** (Code):
```python
# All configurable parameters in one place
DATA_DIR = "data/2026-01-15_MCP-A_Scan/raw/"
OUTPUT_DIR = "data/2026-01-15_MCP-A_Scan/processed/"

# Processing parameters
BASELINE_WINDOW = (0, 100)
INTEGRATION_WINDOW = (120, 180)

# Plotting parameters
PLOT_DPI = 150
COLORMAP = 'viridis'
```

**4. Helper functions** (Code):
```python
def load_waveform(filepath):
    """
    Load waveform from file
    
    Parameters
    ----------
    filepath : str or Path
        Path to waveform file
        
    Returns
    -------
    waveform : ndarray
        Waveform samples
    """
    # Implementation
    pass
```

**5. Main analysis** (Multiple cells with markdown explanations)

**6. Results summary** (Markdown + Code):
```python
# Print key results
print("=== Analysis Summary ===")
print(f"Mean response: {mean_response:.2f}")
print(f"Uniformity: {uniformity:.1%}")
```

### Code Style

**Use meaningful names**:
```python
# Good
baseline_mean = np.mean(waveform[0:100])
integration_window = (120, 180)

# Poor
bm = np.mean(wf[0:100])
win = (120, 180)
```

**Add docstrings**:
```python
def integrate_pulse(waveform, window, dt=1.0):
    """
    Integrate pulse to calculate charge
    
    Parameters
    ----------
    waveform : ndarray
        Baseline-corrected waveform
    window : tuple of int
        (start, end) sample indices
    dt : float, optional
        Time step in ns (default: 1.0)
        
    Returns
    -------
    charge : float
        Integrated charge in ADC·ns
        
    Examples
    --------
    >>> wf = np.array([...])
    >>> charge = integrate_pulse(wf, (100, 200))
    """
    pulse = waveform[window[0]:window[1]]
    return np.sum(np.abs(pulse)) * dt
```

**Use comments judiciously**:
```python
# Calculate baseline from pre-pulse region
baseline = np.mean(waveform[0:100])

# Avoid obvious comments
x = x + 1  # Increment x  ← unnecessary
```

### Function Documentation Format

Use NumPy-style docstrings:

```python
def process_position_scan(data_dir, x_range, y_range, step_size):
    """
    Process complete position scan data
    
    Loads waveforms from all positions, processes them, and creates
    a 2D map of the detector response.
    
    Parameters
    ----------
    data_dir : str or Path
        Directory containing position-labeled subdirectories
    x_range : tuple of float
        (x_min, x_max) in mm
    y_range : tuple of float
        (y_min, y_max) in mm
    step_size : float
        Step size in mm
        
    Returns
    -------
    x_positions : ndarray
        Array of X positions
    y_positions : ndarray
        Array of Y positions
    response_map : ndarray, shape (len(x_positions), len(y_positions))
        2D array of response values
        
    Raises
    ------
    FileNotFoundError
        If data_dir does not exist
    ValueError
        If no data files found
        
    Notes
    -----
    This function assumes position directories are named 'pos_X_Y'
    where X and Y are position coordinates.
    
    Examples
    --------
    >>> x, y, resp = process_position_scan('data/scan1/', 
    ...                                     (0, 50), (0, 50), 2.0)
    >>> plt.pcolormesh(x, y, resp.T)
    """
    # Implementation
    pass
```

### Notebook Maintenance

**Before committing**:
- [ ] Restart kernel and run all cells to verify
- [ ] Clear outputs if very large (or keep if illustrative)
- [ ] Remove debugging code and temporary variables
- [ ] Update "Last Modified" date in header
- [ ] Check that all file paths are relative

**Periodic review**:
- [ ] Update for new Python/package versions
- [ ] Improve based on user feedback
- [ ] Refactor repeated code into functions
- [ ] Add new features as needed

## Test Data Handling

Proper data management ensures reproducibility and prevents data loss.

### Data Collection

**During test**:
1. Use consistent naming: `YYYY-MM-DD_Detector_TestType`
2. Create `README.txt` with test parameters
3. Save configuration files used
4. Log any issues or anomalies

**After test**:
1. Verify all files saved correctly
2. Back up immediately to multiple locations
3. Update [maintenance-log.md](docs/maintenance-log.md)
4. Create GitHub issue for analysis

### Data Storage

**Directory structure**:
```
data/
└── YYYY-MM-DD_TestName/
    ├── raw/              # Never modify
    ├── processed/        # Analysis outputs
    ├── README.txt        # Test metadata
    └── config/           # Configuration files used
```

**What to commit to Git**:
- ✅ Small example data files (< 1 MB)
- ✅ Processed results (HDF5, CSV summary files)
- ✅ Plots and figures (PNG, PDF)
- ✅ README and metadata files
- ❌ Large raw data files (use external storage)
- ❌ Temporary processing files
- ❌ Duplicate data

**For large files**:
- Use Git LFS (Large File Storage)
- Or store on network/cloud and reference in README
- Include data access instructions in documentation

### Data Sharing

When sharing data with collaborators:
1. Include README with context
2. Use standard formats (HDF5, CSV, not proprietary)
3. Document processing steps
4. Include example code to read data
5. Specify any restrictions or requirements

## Documentation Standards

Good documentation helps everyone work effectively.

### Writing Style

- **Be clear and concise**: Avoid jargon where possible
- **Use active voice**: "Configure the digitizer" not "The digitizer should be configured"
- **Be specific**: Include numbers, units, part numbers
- **Provide examples**: Show don't just tell
- **Keep updated**: Documentation that's out of date is worse than none

### Markdown Formatting

**Use headers** for structure:
```markdown
# Main Title (H1)
## Major Section (H2)
### Subsection (H3)
#### Detail (H4)
```

**Use code blocks** with language hints:
````markdown
```python
import numpy as np
```

```bash
./MCP_Scan.bash
```
````

**Use lists**:
```markdown
- Unordered item
- Another item

1. Ordered item
2. Second item
```

**Use tables**:
```markdown
| Column 1 | Column 2 |
|----------|----------|
| Data 1   | Data 2   |
```

**Use emphasis**:
```markdown
*italic* or _italic_
**bold** or __bold__
`code` or inline code
```

### Code Comments

**Python comments**:
```python
# Explain WHY, not WHAT (code shows what)

# Good: Explains reasoning
# Use robust baseline to handle pulses in baseline window
baseline = np.percentile(waveform, 10)

# Poor: Obvious from code
# Calculate baseline
baseline = np.mean(waveform)
```

**Bash comments**:
```bash
#!/bin/bash
# Script: MCP_Scan.bash
# Purpose: Automated position scan of MCP detector
# Author: Name
# Date: 2026-01-15

# Safety: Ensure HV is off before running
# Usage: ./MCP_Scan.bash
```

### Documentation Updates

**When to update docs**:
- Adding new features → update relevant guide
- Changing workflow → update CONTRIBUTING.md
- New equipment → update hardware-setup.md
- New procedure → update test-procedures.md
- Bug fixes → update if procedure was incorrect

**Keep docs synchronized**:
- Cross-reference between documents
- Update "Last Modified" date
- Test that links still work
- Verify examples still run

---

## Getting Help

**Questions about**:
- Testing procedures → See [docs/test-procedures.md](docs/test-procedures.md)
- Hardware setup → See [docs/hardware-setup.md](docs/hardware-setup.md)
- Analysis → See [docs/analysis-guide.md](docs/analysis-guide.md)
- General questions → Open an issue with `type: question` label

**Need assistance**:
- Post in team communication channel
- Open GitHub issue
- Contact lab manager (see contact info in docs)

---

Thank you for contributing! Your work helps advance our detector testing capabilities. 🚀

---

*Last Updated: 2026-01-15*
