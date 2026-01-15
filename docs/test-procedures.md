# Test Procedures and Standard Operating Procedures 🔬

Comprehensive guide for conducting MCP-PMT detector tests safely and consistently.

## Table of Contents
- [Safety First](#safety-first)
- [Equipment Required](#equipment-required)
- [MCP Position Scan](#mcp-position-scan)
- [Photek Gain Curve Measurement](#photek-gain-curve-measurement)
- [Laser Scan Analysis](#laser-scan-analysis)
- [Data Archiving](#data-archiving)
- [Test Session Checklist](#test-session-checklist)
- [Emergency Procedures](#emergency-procedures)
- [Contact Information](#contact-information)

## Safety First

**READ THIS SECTION BEFORE ANY TEST**

### High Voltage Safety ⚡

- **NEVER** touch equipment while HV is applied
- **ALWAYS** turn off HV before making connections
- **VERIFY** HV is off with meter before servicing
- **USE** insulated tools when working near HV
- **POST** HV warning signs on equipment
- **WAIT** for capacitors to discharge (>30 seconds after power off)
- **KNOW** the location of emergency power cutoff

**HV Operating Limits**:
- Maximum voltage: ⚠️ TODO (check MCP-PMT specs)
- Ramp rate: ⚠️ TODO
- Never exceed manufacturer specifications

### Laser Safety 🔴

- **NEVER** look directly into laser beam
- **ALWAYS** wear appropriate laser safety glasses
- **ENSURE** laser interlocks are functional before operation
- **USE** beam blocks when aligning
- **POST** laser safety signs on entry doors
- **VERIFY** Class and wavelength of laser
- **KEEP** beam path enclosed or at appropriate height
- **KNOW** the location of laser emergency shutoff

**Laser Operating Procedures**:
1. Verify enclosure is closed and locked
2. Check interlocks are functional
3. Post "LASER IN USE" sign
4. Ensure only trained personnel present
5. Never bypass interlocks

### Interlock Safety 🔒

**Before every test session**:
- Test enclosure interlocks (open door → laser should stop)
- Test emergency stop buttons (all accessible)
- Verify warning lights function
- Check that safety signs are posted
- Ensure fire extinguisher is accessible

**During operation**:
- Never bypass interlocks
- Keep enclosure closed during laser operation
- Monitor interlock status indicators
- Report any interlock malfunctions immediately

**Emergency interlock bypass**:
- Only by authorized personnel
- With written safety plan
- With additional safety measures in place

## Equipment Required

### Standard Test Setup

**Essential Equipment**:
- [ ] MCP-PMT detector (specify model/S/N)
- [ ] CAEN digitizer (V1742 or DT5742)
- [ ] HV power supply
- [ ] Laser system with trigger output
- [ ] XY translation stage and controller
- [ ] DAQ computer with software installed
- [ ] Light-tight enclosure
- [ ] Oscilloscope (for diagnostics)

**Cables and Connectors**:
- [ ] HV cable (SHV/MHV rated)
- [ ] 50Ω coaxial cables (BNC/SMA)
- [ ] Trigger cable
- [ ] USB/Ethernet cables for control
- [ ] Power cables

**Safety Equipment**:
- [ ] Laser safety glasses (appropriate wavelength)
- [ ] HV warning signs
- [ ] Insulated tools
- [ ] Multimeter (for HV verification)
- [ ] IR viewer card (for IR lasers)

**Calibration Equipment** (quarterly):
- [ ] Precision HV meter
- [ ] Optical power meter
- [ ] Precision positioning target

**Consumables**:
- [ ] Lens cleaning paper
- [ ] Isopropanol (for optics cleaning)
- [ ] Lab notebook for manual logs

See [hardware-setup.md](hardware-setup.md) for detailed equipment specifications.

## MCP Position Scan

**Purpose**: Map the spatial response of the MCP-PMT detector by scanning a laser beam across the active area.

**Duration**: 2-4 hours (depending on grid resolution)

**Prerequisites**:
- System assembled per [hardware-setup.md](hardware-setup.md)
- All safety checks completed
- Calibrations up to date

### Setup Procedure

1. **Verify system status**:
   - [ ] MCP-PMT mounted securely on XY stage
   - [ ] HV supply OFF and disconnected
   - [ ] Laser in SAFE mode
   - [ ] Digitizer powered and connected
   - [ ] Enclosure interlocks functional

2. **Configure scan parameters**:
   - Edit `MCP_Scan.bash` script
   - Set scan range (X min/max, Y min/max) in mm
   - Set step size (typically 1-5 mm)
   - Set number of events per position (typically 1000-10000)
   - Set output directory

   Example:
   ```bash
   X_MIN=0
   X_MAX=50
   Y_MIN=0
   Y_MAX=50
   STEP=2
   EVENTS_PER_POS=5000
   OUTPUT_DIR="data/scan_$(date +%Y%m%d_%H%M%S)"
   ```

3. **Set digitizer configuration**:
   - Load appropriate config: `WaveDumpConfig.txt` or `WaveDumpConfig_X742.txt`
   - Trigger threshold: ⚠️ TODO (typical value)
   - Trigger mode: External or self-trigger
   - Record length: ⚠️ TODO (typical 200-1024 samples)
   - Post-trigger: ⚠️ TODO (typical 50%)
   - Sampling rate: Check CAEN model specs

4. **Configure HV**:
   - **VERIFY HV IS OFF**
   - Connect HV cable to MCP-PMT
   - Set target voltage: ⚠️ TODO (check detector specification)
   - **DO NOT TURN ON YET**

5. **Laser configuration**:
   - Set laser power: ⚠️ TODO (low enough for single photon regime)
   - Set trigger rate: ⚠️ TODO (typical 1-10 kHz)
   - Verify beam alignment on detector center
   - Ensure beam size is appropriate (< step size)

### Running the Scan

1. **Pre-flight checks**:
   - [ ] All personnel wearing laser safety glasses
   - [ ] Enclosure closed and locked
   - [ ] Interlocks tested and functional
   - [ ] "LASER IN USE" sign posted
   - [ ] Emergency procedures reviewed

2. **Power up sequence**:
   - [ ] Power on digitizer
   - [ ] Power on XY stage controller
   - [ ] Home XY stage (run homing sequence)
   - [ ] **Power on HV supply, SLOWLY ramp to operating voltage**
   - [ ] Wait for HV to stabilize (>1 minute)
   - [ ] Enable laser (low power test mode first)

3. **Initial verification**:
   - [ ] Verify detector signals on oscilloscope
   - [ ] Check signal amplitude and noise
   - [ ] Verify trigger rate is reasonable
   - [ ] Test data acquisition (few events)
   - [ ] Check that files are being saved correctly

4. **Start scan**:
   ```bash
   ./MCP_Scan.bash
   ```
   
   The script will:
   - Move stage to each (X, Y) position
   - Collect specified number of events
   - Save waveforms to position-labeled files
   - Log position and timestamp
   - Display progress

5. **Monitor during scan**:
   - [ ] Check progress periodically
   - [ ] Verify data files are being created
   - [ ] Monitor trigger rate stability
   - [ ] Watch for error messages
   - [ ] Ensure stage is moving smoothly
   
   **Scan duration estimate**: 
   - Positions: (X_range/step) × (Y_range/step)
   - Time per position: Events / trigger_rate + overhead
   - Example: 25×25 positions, 5000 events at 5 kHz ≈ 2 hours

6. **Completion**:
   - Script will return to home position
   - Verify all positions were scanned
   - Check log file for errors

### Post-Test Procedure

1. **Shutdown sequence**:
   - [ ] Disable laser (set to SAFE mode)
   - [ ] **Ramp down HV supply SLOWLY to 0 V**
   - [ ] Wait for HV to discharge (>30 seconds)
   - [ ] Turn off HV supply
   - [ ] Power off digitizer
   - [ ] Note final stage position

2. **Data verification**:
   - [ ] Check that all expected data files exist
   - [ ] Verify file sizes are reasonable (not empty or corrupted)
   - [ ] Run quick analysis to check data quality
   - [ ] Back up data immediately (see [Data Archiving](#data-archiving))

3. **Documentation**:
   - [ ] Record test in lab notebook
   - [ ] Note detector S/N, HV setting, laser power
   - [ ] Record any anomalies or issues
   - [ ] Update [maintenance-log.md](maintenance-log.md)

### Expected Results

**Good scan**:
- Uniform response across active area (within ~20%)
- Clear signal pulses with good SNR
- No dead spots or anomalies
- Smooth spatial variation

**Red flags**:
- Large dead regions
- Extremely non-uniform response
- No signal in areas that should respond
- Excessive noise or baseline issues

**Analysis**: Use `LaserScan.ipynb` notebook (see [analysis-guide.md](analysis-guide.md))

### Troubleshooting

| Problem | Possible Cause | Solution |
|---------|---------------|----------|
| No signal at any position | HV not applied, laser not aligned | Check HV, verify laser firing, check alignment |
| Signal only at some positions | Stage position error, beam clipping | Recalibrate stage, check beam alignment |
| Excessive noise | Ground loop, poor cable | Check grounding, replace cables |
| Stage not moving | Controller error, limit hit | Check controller, verify position limits |
| File write errors | Disk full, permission error | Check disk space, verify write permissions |
| Scan crashes mid-run | Software bug, communication error | Note position, restart from last position |

## Photek Gain Curve Measurement

**Purpose**: Characterize the MCP-PMT gain as a function of applied high voltage.

**Duration**: 1-2 hours

**Prerequisites**:
- System assembled and functional
- Safety checks completed
- Detector previously tested (position scan completed)

### Setup Procedure

1. **Configure system**:
   - [ ] MCP-PMT in fixed position (centered on active area)
   - [ ] Laser aligned for uniform illumination
   - [ ] HV supply OFF
   - [ ] Digitizer configured for charge integration

2. **Set measurement parameters**:
   - Voltage range: ⚠️ TODO (e.g., 800 V to 2000 V)
   - Voltage step: ⚠️ TODO (e.g., 50 V or 100 V)
   - Events per voltage: ⚠️ TODO (e.g., 10000)
   - Laser intensity: Low (single photon regime)

3. **Prepare data collection**:
   - Create output directory
   - Prepare log file for HV settings
   - Set up digitizer for waveform integration

### Running the Measurement

1. **Start at minimum voltage**:
   - Set HV to starting voltage
   - Ramp up slowly
   - Wait for stabilization (1-2 minutes)

2. **For each voltage step**:
   - [ ] Set HV to target voltage
   - [ ] Wait for stabilization
   - [ ] Record HV setting
   - [ ] Collect events (waveforms)
   - [ ] Monitor signal quality
   - [ ] Save data with voltage label
   
   Example manual procedure:
   ```bash
   # For each voltage
   ./wavedump WaveDumpConfig.txt -o data/gaincurve/HV_1500V/
   # Collect specified number of events, then stop
   ```

3. **Complete voltage sweep**:
   - Step through all voltages
   - Record any issues or anomalies
   - Monitor for breakdown or excessive current

### Post-Test Procedure

1. **Shutdown**:
   - [ ] Ramp HV down to 0 V slowly
   - [ ] Turn off HV supply
   - [ ] Disable laser
   - [ ] Power down digitizer

2. **Data verification**:
   - [ ] All voltage points collected
   - [ ] File sizes reasonable
   - [ ] Quick check of data quality

3. **Analysis**:
   - Use `Photek_gaincurve.ipynb` notebook
   - Fit gain curve to exponential model
   - Extract gain vs. HV parameters
   - Identify optimal operating voltage

### Expected Results

**Typical gain curve**:
- Exponential increase with voltage
- Gain: 10³ to 10⁶ (depending on voltage)
- Plateau region at high voltage (saturation)
- No breakdown or irregular behavior

**Gain formula** (see [analysis-guide.md](analysis-guide.md)):
```
Gain(V) = G₀ × exp((V - V₀) / V_char)
```

### Troubleshooting

| Problem | Possible Cause | Solution |
|---------|---------------|----------|
| No signal even at high HV | Laser off, detector damaged | Check laser, verify HV connection |
| Gain too low | HV too low, detector aged | Increase HV, check detector specs |
| Irregular gain curve | Instability, poor contact | Check connections, increase wait time |
| Breakdown at high HV | Exceeding rating, contamination | Reduce max voltage, clean detector |

## Laser Scan Analysis

**Purpose**: Process and analyze laser scan data to create spatial response maps.

**Prerequisites**:
- Position scan data collected (see [MCP Position Scan](#mcp-position-scan))
- Analysis environment set up (Python, Jupyter)

**Procedure**: See detailed instructions in [analysis-guide.md](analysis-guide.md)

**Quick steps**:
1. Open `LaserScan.ipynb` notebook
2. Configure data path and parameters
3. Load waveforms from all positions
4. Process waveforms (baseline, integration, peak finding)
5. Create 2D heatmaps of response
6. Export plots and results

**Expected output**:
- 2D heatmap showing spatial response
- Uniformity metrics
- Dead spot identification
- Export to HDF5 or CSV

## Data Archiving

**CRITICAL**: Back up all test data immediately after acquisition.

### Directory Structure

Organize data with consistent structure:

```
data/
├── YYYY-MM-DD_TestName/
│   ├── raw/                    # Raw waveform files
│   │   ├── pos_X_Y/            # Position-labeled directories
│   │   │   └── wave_*.dat      # Waveform data files
│   │   └── metadata.txt        # Test parameters
│   ├── processed/              # Processed data
│   │   ├── heatmap.png
│   │   ├── results.hdf5
│   │   └── analysis.log
│   └── README.txt              # Test description
```

Example:
```
data/
├── 2026-01-15_MCP-A_PositionScan/
│   ├── raw/
│   │   ├── pos_10.0_10.0/
│   │   ├── pos_10.0_12.0/
│   │   └── ...
│   ├── processed/
│   └── README.txt
└── 2026-01-20_MCP-A_GainCurve/
    └── ...
```

### Backup Procedure

1. **Immediate backup** (same day as test):
   - [ ] Copy data to local RAID storage
   - [ ] Verify file integrity (check file sizes)
   - [ ] Create README with test details

2. **Long-term archive** (within 1 week):
   - [ ] Copy to network storage / NAS
   - [ ] Backup to external drive
   - [ ] Cloud backup (if policy allows)

3. **Metadata**:
   Create `README.txt` in each test directory:
   ```
   Test Date: YYYY-MM-DD
   Detector: MCP-A S/N 12345
   Test Type: Position Scan
   Operator: [Name]
   HV Setting: 1800 V
   Laser Power: 10 μW
   Scan Range: X: 0-50 mm, Y: 0-50 mm
   Step Size: 2 mm
   Events per Position: 5000
   Notes: [Any relevant notes]
   ```

4. **Data retention**:
   - Raw data: Keep indefinitely
   - Processed data: Keep indefinitely
   - Temporary/debug files: Delete after analysis confirmed

### Data Management Best Practices

- Use consistent naming conventions
- Include date in directory names (YYYY-MM-DD format)
- Never modify raw data files
- Keep analysis separate from raw data
- Document any data quality issues
- Maintain backup verification log

## Test Session Checklist

Use this checklist for every test session:

### Pre-Test (15-30 minutes before)

- [ ] Review test procedure and goals
- [ ] Check equipment status (any maintenance needed?)
- [ ] Verify calibrations are current (see [calibration-log.md](calibration-log.md))
- [ ] Gather all required equipment
- [ ] Check safety equipment (glasses, signs, etc.)
- [ ] Review emergency procedures with all personnel
- [ ] Assign roles (operator, data monitor, safety observer)

### Safety Verification

- [ ] Test all interlocks (door, emergency stops)
- [ ] Check that HV is OFF
- [ ] Verify laser is in SAFE mode
- [ ] Post appropriate warning signs
- [ ] Ensure fire extinguisher accessible
- [ ] Brief all personnel on hazards
- [ ] Check that only trained personnel present

### System Startup

- [ ] Visual inspection (loose cables, damage, etc.)
- [ ] Power on support equipment
- [ ] Power on DAQ computer and open software
- [ ] Home XY stage (if applicable)
- [ ] Power on digitizer
- [ ] Load configuration files
- [ ] **Last**: Ramp up HV (if needed)
- [ ] **Last**: Enable laser

### During Test

- [ ] Monitor data collection
- [ ] Log any anomalies or issues
- [ ] Verify data files being saved
- [ ] Maintain safe operating conditions
- [ ] Communicate clearly with team

### Post-Test

- [ ] **First**: Disable laser (SAFE mode)
- [ ] **First**: Ramp down HV to 0 V
- [ ] Power down equipment in reverse order
- [ ] Verify all data saved
- [ ] Back up data immediately
- [ ] Complete log entries ([maintenance-log.md](maintenance-log.md))
- [ ] Secure lab (lock enclosure, turn off lights)
- [ ] Debrief with team (issues, improvements)

### Documentation

- [ ] Update lab notebook with test details
- [ ] Create data README file
- [ ] Note any equipment issues
- [ ] Schedule follow-up tasks
- [ ] Update calibration logs if applicable

## Emergency Procedures

### Electrical Shock

1. **DO NOT TOUCH** the person if still in contact with HV
2. Turn off HV power immediately (emergency shutoff)
3. Once safe, provide first aid / call emergency services
4. Do not restart system until investigated

### Laser Eye Exposure

1. Move person away from laser
2. Do not rub eyes
3. Seek medical attention immediately
4. Report incident to laser safety officer
5. Do not restart laser until investigated

### Fire

1. Evacuate area immediately
2. Call emergency services
3. Use fire extinguisher only if safe (Class C for electrical)
4. Do not use water on electrical fires
5. Do not re-enter until cleared

### Equipment Failure / Unusual Behavior

1. Stop test immediately
2. Put system in safe state (HV off, laser safe)
3. Document what happened
4. Do not restart until investigated
5. Consult with supervisor or senior personnel

### Emergency Shutdown Procedure

**If any emergency**:
1. Press emergency stop button (if available)
2. Turn off laser (key switch or main power)
3. Turn off HV supply
4. Evacuate if necessary

**Emergency contacts**: See below

## Contact Information

### Emergency

- **Emergency Services**: 911 (or local emergency number)
- **Campus Security**: ⚠️ TODO
- **First Aid**: ⚠️ TODO

### Personnel

| Role | Name | Phone | Email |
|------|------|-------|-------|
| Lab Manager | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |
| Safety Officer | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |
| Laser Safety Officer | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |
| Technical Support | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |

### Equipment Support

| Equipment | Vendor | Contact | Phone |
|-----------|--------|---------|-------|
| CAEN Digitizer | CAEN | ⚠️ TODO | ⚠️ TODO |
| MCP-PMT | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |
| Laser System | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |

⚠️ **Action Required**: Update all contact information.

---

**Remember**: Safety first, always. When in doubt, stop and consult.

---

*Last Updated: 2026-01-15*
