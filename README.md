# DIRC Detector Tests

Comprehensive testing and analysis framework for MCP-PMT detectors used in DIRC (Detection of Internally Reflected Cherenkov light) systems.

[![GitHub issues](https://img.shields.io/github/issues/NHPGlasgow/DIRC-DetectorTests)](https://github.com/NHPGlasgow/DIRC-DetectorTests/issues)
[![GitHub forks](https://img.shields.io/github/forks/NHPGlasgow/DIRC-DetectorTests)](https://github.com/NHPGlasgow/DIRC-DetectorTests/network)
[![GitHub stars](https://img.shields.io/github/stars/NHPGlasgow/DIRC-DetectorTests)](https://github.com/NHPGlasgow/DIRC-DetectorTests/stargazers)
[![GitHub license](https://img.shields.io/github/license/NHPGlasgow/DIRC-DetectorTests)](https://github.com/NHPGlasgow/DIRC-DetectorTests/blob/main/LICENSE)

## Overview

This repository contains tools, procedures, and analysis notebooks for characterizing Micro-Channel Plate Photomultiplier Tubes (MCP-PMTs) used in DIRC detector systems. The framework supports comprehensive detector testing including spatial response mapping, gain characterization, and timing analysis.

### Key Features

- 🔬 **Automated Testing**: Position scanning with XY translation stage
- 📊 **Analysis Tools**: Jupyter notebooks for data processing and visualization
- 🗂️ **Data Management**: Structured workflow for data collection and archiving
- 📝 **Documentation**: Complete guides for hardware, procedures, and analysis
- 🔒 **Safety First**: Comprehensive safety procedures for HV and laser systems
- 🤝 **Collaborative**: GitHub-based workflow with issue tracking and milestones

## Repository Structure

```
DIRC-DetectorTests/
├── LaserScan.ipynb              # Spatial response analysis
├── Photek_gaincurve.ipynb       # Gain vs voltage characterization
├── MCP_Scan.bash                # Automated position scan script
├── WaveDumpConfig.txt           # CAEN digitizer configuration
├── WaveDumpConfig_X742.txt      # X742 digitizer configuration
├── wavedump                     # CAEN digitizer executable
├── dev/                         # Development notebooks and scripts
│   ├── MCP_analysis.ipynb
│   ├── fit_charge.ipynb
│   ├── fit_timing.ipynb
│   └── ...
├── docs/                        # Documentation
│   ├── test-procedures.md       # Standard operating procedures
│   ├── analysis-guide.md        # Analysis guide
│   ├── hardware-setup.md        # Hardware setup and assembly
│   ├── calibration-log.md       # Equipment calibration records
│   ├── maintenance-log.md       # Maintenance and service log
│   └── images/                  # Documentation images
│       ├── hardware/
│       ├── diagrams/
│       ├── results/
│       └── archive/
├── data/                        # Test data (not in repo, local only)
│   └── YYYY-MM-DD_TestName/
│       ├── raw/
│       └── processed/
├── CONTRIBUTING.md              # Contribution guidelines
└── README.md                    # This file
```

## Quick Start

### Prerequisites

**Hardware**:
- MCP-PMT detector
- CAEN digitizer or Oscilloscope for readout
- High voltage power supply
- Laser system with trigger output
- XY translation stage and controller
- DAQ computer

**Software**:
- Linux-based OS (Ubuntu recommended) or Windows with WSL
- Python 3.8 or later
- Jupyter Notebook or JupyterLab
- CAEN digitizer software and drivers

### Installation

1. **Clone the repository**:
   ```bash
   git clone https://github.com/NHPGlasgow/DIRC-DetectorTests.git
   cd DIRC-DetectorTests
   ```

2. **Set up Python environment**:
   ```bash
   # Using venv
   python -m venv venv
   source venv/bin/activate  # On Windows: venv\Scripts\activate
   
   # Install required packages
   pip install numpy scipy matplotlib jupyter h5py pandas
   ```

3. **Install CAEN software**:
   - Download digitizer drivers from [CAEN website](https://www.caen.it)
   - Follow vendor installation instructions
   - Verify `wavedump` executable works

4. **Configure hardware**:
   - Follow [hardware-setup.md](docs/hardware-setup.md) for assembly
   - Edit `WaveDumpConfig.txt` for your digitizer settings
   - Verify all safety interlocks are functional

5. **Verify installation**:
   ```bash
   # Test digitizer connection
   ./wavedump -h
   
   # Start Jupyter
   jupyter notebook
   # Open LaserScan.ipynb and run first cells
   ```

### Running Tests

1. **Review safety procedures**: Read [test-procedures.md](docs/test-procedures.md) Safety First section

2. Scan scipt: **Configure scan parameters** in `MCP_Scan.bash`:
   ```bash
   X_MIN=0
   X_MAX=50
   Y_MIN=0
   Y_MAX=50
   STEP=2
   EVENTS_PER_POS=5000
   ```
   
   **Run position scan**:
   ```bash
   ./MCP_Scan.bash
   ```

3. **Data analysis**. e.g. with `LaserScan.ipynb`:
   - Open notebook in Jupyter
   - Set data path to your scan directory
   - Run all cells to generate heatmaps

See [test-procedures.md](docs/test-procedures.md) for detailed procedures.

## Available Tests

| Test Type | Script/Notebook | Purpose | Duration | Documentation |
|-----------|-----------------|---------|----------|---------------|
| **Position Scan** | `MCP_Scan.bash` + `LaserScan.ipynb` | Map spatial response of detector | 2-4 hrs | [Test Procedures](docs/test-procedures.md#mcp-position-scan) |
| **Gain Curve** | Manual + `Photek_gaincurve.ipynb` | Characterize gain vs HV | 1-2 hrs | [Test Procedures](docs/test-procedures.md#photek-gain-curve-measurement) |
| **Timing Analysis** | `dev/fit_timing.ipynb` | Analyze timing resolution | Variable | [Analysis Guide](docs/analysis-guide.md) |
| **Charge Distribution** | `dev/fit_charge.ipynb` | Analyze charge distributions | Variable | [Analysis Guide](docs/analysis-guide.md) |
... more to come.

## Data Management

### Data Organization

Data is kept either on the scratch or work disks.
Organize test data with consistent structure:

```
data/
└── YYYY-MM-DD_DetectorName_TestType/
    ├── raw/                    # Raw waveform files (never modify)
    ├── processed/              # Analysis outputs (HDF5, CSV, plots)
    ├── README.txt              # Test metadata
    └── config/                 # Configuration files used
```

### Backup Procedure

**Critical**: Back up all test data immediately after acquisition!

1. **Immediate** (same day): Copy to local RAID storage
2. **Short-term** (within 1 week): Copy to network storage
3. **Long-term**: Archive to external drives and/or cloud

See [test-procedures.md](docs/test-procedures.md#data-archiving) for detailed guidelines.

### Data Formats

- **Raw waveforms**: CAEN binary format (convert with `wavedump2csv.py`)
- **Processed data**: HDF5 (recommended) or CSV
- **Plots**: PNG (for documentation) and PDF (for publications)
- **Metadata**: Plain text README files

## Contributing

We welcome contributions from all team members! Please follow our workflow:

### Quick Contribution Guide

1. **Create an issue** for tasks, bugs, or features
2. **Create a branch** from `dev`:
   ```bash
   git checkout dev
   git pull origin dev
   git checkout -b feature/your-feature-name
   ```
3. **Make changes** and commit with descriptive messages
4. **Push and create Pull Request** to `dev` branch
5. **Request review** from team member
6. **Merge** after approval

### Branching Strategy

- `main`: Production-ready code
- `dev`: Integration branch for development
- `feature/*`: New features
- `test/*`: Test-specific branches
- `bugfix/*`: Bug fixes
- `docs/*`: Documentation updates

See [CONTRIBUTING.md](CONTRIBUTING.md) for detailed guidelines.

## Documentation

Comprehensive documentation is available in the `docs/` directory:

### For Users

- **[Test Procedures](docs/test-procedures.md)** 🔬
  - Safety procedures (HV, laser, interlocks)
  - Standard operating procedures for all tests
  - Equipment requirements and setup
  - Test session checklists
  - Emergency procedures

- **[Analysis Guide](docs/analysis-guide.md)** 📊
  - Jupyter notebook usage
  - Data processing workflows
  - Utility functions reference
  - Troubleshooting common issues
  - Export and visualization guidelines

- **[Hardware Setup](docs/hardware-setup.md)** 🔧
  - Equipment inventory and specifications
  - Assembly instructions
  - Calibration procedures
  - System diagrams and wiring
  - Hardware troubleshooting

### For Contributors

- **[Contributing Guide](CONTRIBUTING.md)** 🤝
  - How to report issues
  - Branching and commit guidelines
  - Pull request process
  - Notebook best practices
  - Documentation standards

### Maintenance Logs

- **[Calibration Log](docs/calibration-log.md)** - Equipment calibration records
- **[Maintenance Log](docs/maintenance-log.md)** - Service and maintenance history

## Safety Information

⚠️ **IMPORTANT**: Read all safety documentation before operating equipment.

### Hazards

**High Voltage** ⚡:
- MCP-PMT operates at up to several kV
- Always turn off HV before making connections
- Verify HV is off with meter before servicing
- Follow [lockout/tagout procedures](docs/test-procedures.md#high-voltage-safety)

**Laser** 🔴:
- Class 3B or Class 4 laser (check your system)
- Never look directly into beam
- Always wear appropriate laser safety glasses
- Ensure interlocks are functional
- Follow [laser safety procedures](docs/test-procedures.md#laser-safety)

**Electrical** ⚡:
- Turn off power before servicing
- Ensure proper grounding
- Keep liquids away from electronics

### Safety Resources

- [Safety procedures](docs/test-procedures.md#safety-first)
- [Emergency procedures](docs/test-procedures.md#emergency-procedures)
- [Hardware safety](docs/hardware-setup.md#safety-summary)
- Emergency contacts in [test-procedures.md](docs/test-procedures.md#contact-information)

## Workflow

### Task Planning

Use **GitHub Issues** to plan and track work:
- Create issues for tests, analysis tasks, bugs, features
- Use **labels** to categorize (priority, type, component)
- Organize with **milestones** for test campaigns
- Assign issues to team members

### Development Workflow

1. **Plan**: Create issue describing the task
2. **Branch**: Create feature/test branch from `dev`
3. **Work**: Make changes, commit regularly
4. **Test**: Verify changes work as expected
5. **Document**: Update relevant documentation
6. **Review**: Create PR and request review
7. **Merge**: Merge to `dev` after approval
8. **Close**: Close related issues

### Test Workflow

1. **Plan**: Create test issue with parameters and goals
2. **Setup**: Assemble and verify hardware
3. **Safety**: Complete safety checklist
4. **Run**: Execute test procedure
5. **Verify**: Check data quality immediately
6. **Backup**: Archive data to multiple locations
7. **Analyze**: Process data with notebooks
8. **Document**: Update logs, create results issue
9. **Review**: Present results to team

## Team and Contact

### Team Members

⚠️ **TODO**: Update with your team information

| Role | Name | Email | Responsibilities |
|------|------|-------|------------------|
| Lab Manager | [Name] | [email] | Overall coordination |
| Hardware Lead | [Name] | [email] | Equipment setup and maintenance |
| Analysis Lead | [Name] | [email] | Data analysis and software |
| Safety Officer | [Name] | [email] | Safety procedures and training |

### Contact Information

- **Lab**: ⚠️ TODO
- **Email**: ⚠️ TODO
- **GitHub**: https://github.com/NHPGlasgow/DIRC-DetectorTests

### Office Hours / Lab Access

⚠️ **TODO**: Add lab access information and availability

## Acknowledgments

This work is supported by [funding agency / institution].

Equipment:
- CAEN digitizers and DAQ software
- [Detector manufacturer]
- [Laser manufacturer]
- [Translation stage manufacturer]

Software tools:
- Python scientific stack (NumPy, SciPy, Matplotlib)
- Jupyter Project
- CAEN WaveDump

## License

⚠️ **TODO**: Add license information

[Specify license or indicate proprietary/internal use]

## Citation

If you use this work in publications, please cite:

⚠️ **TODO**: Add citation format

```
[Authors], "DIRC Detector Testing Framework", 
GitHub repository, https://github.com/NHPGlasgow/DIRC-DetectorTests (Year)
```

## Troubleshooting

**Common issues**:

1. **Digitizer not found**:
   - Check USB/Ethernet connection
   - Verify drivers installed: `lsusb` (Linux) or Device Manager (Windows)
   - Try different USB port
   - See [hardware troubleshooting](docs/hardware-setup.md#hardware-troubleshooting-guide)

2. **No signal from detector**:
   - Verify HV is applied and at correct voltage
   - Check signal cable connections
   - Verify laser is firing
   - Lower digitizer trigger threshold
   - See [test procedures troubleshooting](docs/test-procedures.md#troubleshooting)

3. **Notebook errors**:
   - Ensure all packages installed: `pip install numpy scipy matplotlib jupyter`
   - Check data path is correct
   - Verify file format matches loading function
   - See [analysis troubleshooting](docs/analysis-guide.md#troubleshooting)

4. **Stage not moving**:
   - Check controller power and connections
   - Verify communication (USB/serial)
   - Check position limits
   - Run homing sequence
   - See [hardware troubleshooting](docs/hardware-setup.md#hardware-troubleshooting-guide)

**For more help**:
- Check documentation in `docs/`
- Open an issue on GitHub
- Contact team members (see above)

## Project Status and Roadmap

### Current Status

- ✅ Basic testing infrastructure operational
- ✅ Position scan automation
- ✅ Gain curve analysis
- ✅ Documentation framework
- 🚧 Advanced analysis tools (in development)
- 📋 Multi-detector comparison (planned)

### Roadmap

**Near-term** (next 1-3 months):
- [ ] Complete hardware documentation with photos/diagrams
- [ ] Expand analysis notebook library
- [ ] Implement automated quality checks
- [ ] Add timing analysis workflows

**Mid-term** (3-6 months):
- [ ] Multi-detector testing framework
- [ ] Database for test results
- [ ] Automated report generation
- [ ] Web dashboard for monitoring

**Long-term** (6+ months):
- [ ] Machine learning for defect detection
- [ ] Integration with detector simulation
- [ ] Publication-ready plotting templates
- [ ] Collaboration with other groups

See [GitHub Milestones](https://github.com/NHPGlasgow/DIRC-DetectorTests/milestones) for detailed plans.

## Updates and Changelog

**2026-01-15**: Documentation framework established
- Added comprehensive documentation in `docs/`
- Created CONTRIBUTING.md with workflow guidelines
- Established directory structure for images and logs
- Updated README with full project overview

⚠️ **TODO**: Maintain changelog for significant updates

---

## Quick Links

**Documentation**:
- 📋 [Test Procedures](docs/test-procedures.md)
- 📊 [Analysis Guide](docs/analysis-guide.md)
- 🔧 [Hardware Setup](docs/hardware-setup.md)
- 🤝 [Contributing](CONTRIBUTING.md)

**Logs**:
- 📝 [Calibration Log](docs/calibration-log.md)
- 🔧 [Maintenance Log](docs/maintenance-log.md)

**GitHub**:
- 🐛 [Issues](https://github.com/NHPGlasgow/DIRC-DetectorTests/issues)
- 🎯 [Milestones](https://github.com/NHPGlasgow/DIRC-DetectorTests/milestones)
- 🔀 [Pull Requests](https://github.com/NHPGlasgow/DIRC-DetectorTests/pulls)

---

*Last Updated: 2026-01-15*

**Need help?** Open an issue or contact the team! 🚀
