# Hardware Setup Guide 🔧

Complete guide for assembling and configuring the MCP-PMT test system.

## Table of Contents
- [Equipment Inventory](#equipment-inventory)
- [System Overview](#system-overview)
- [Assembly Instructions](#assembly-instructions)
- [Calibration Procedures](#calibration-procedures)
- [Verification](#verification)
- [Troubleshooting](#troubleshooting)
- [Maintenance](#maintenance)

## Equipment Inventory

| Component | Model | S/N | Purpose | Status |
|-----------|-------|-----|---------|--------|
| MCP-PMT Detector | ⚠️ TODO | ⚠️ TODO | Photon detection | ⚠️ TODO |
| CAEN Digitizer | ⚠️ V1742/DT5742 | ⚠️ TODO | Waveform digitization | ⚠️ TODO |
| HV Power Supply | ⚠️ TODO | ⚠️ TODO | MCP bias voltage | ⚠️ TODO |
| Laser System | ⚠️ TODO | ⚠️ TODO | Photon source | ⚠️ TODO |
| XY Translation Stage | ⚠️ TODO | ⚠️ TODO | Position scanning | ⚠️ TODO |
| Stage Controller | ⚠️ TODO | ⚠️ TODO | Stage motion control | ⚠️ TODO |
| Optical Components | ⚠️ TODO | ⚠️ TODO | Beam shaping/focusing | ⚠️ TODO |
| DAQ Computer | ⚠️ TODO | ⚠️ TODO | Data acquisition | ⚠️ TODO |
| Cables & Connectors | Various | - | Signal/power routing | ⚠️ TODO |
| Light-tight enclosure | ⚠️ TODO | ⚠️ TODO | Dark environment | ⚠️ TODO |

⚠️ **Action Required**: Update this table with specific model numbers and serial numbers.

## System Overview

### System Wiring Diagram

```
┌──────────────────────────────────────────────────────────────┐
│                    MCP-PMT TEST SYSTEM                        │
└──────────────────────────────────────────────────────────────┘

                         ┌─────────────┐
                         │  DAQ COMPUTER│
                         │             │
                         └──────┬──────┘
                                │ USB/Ethernet
                    ┌───────────┼───────────┐
                    │           │           │
              ┌─────▼────┐ ┌───▼────┐ ┌───▼─────┐
              │   CAEN   │ │  Stage │ │   HV    │
              │Digitizer │ │Controller│ │ Supply  │
              └─────┬────┘ └───┬────┘ └────┬────┘
                    │           │           │
          Signal    │           │           │ HV
         (Coax)     │           │ Control   │
                    │           │           │
              ┌─────▼───────────▼───────────▼─────┐
              │                                    │
              │      LIGHT-TIGHT ENCLOSURE         │
              │                                    │
              │    ┌──────┐        ┌──────────┐   │
              │    │Laser │───────▶│ MCP-PMT  │   │
              │    │System│ Photons│(on XY    │   │
              │    └──────┘        │ Stage)   │   │
              │                    └──────────┘   │
              └────────────────────────────────────┘
```

⚠️ **TODO**: Replace with actual wiring diagram image in `docs/images/diagrams/`

### Signal Flow

1. **Trigger**: Laser pulse or external trigger
2. **Detection**: MCP-PMT converts photons to electrical signal
3. **Digitization**: CAEN digitizer samples waveform
4. **Transfer**: Data sent to DAQ computer
5. **Storage**: Waveforms saved for analysis

## Assembly Instructions

### Safety First! ⚠️

**Before starting**:
- Read all safety documentation
- Ensure HV power supply is OFF
- Verify laser is in SAFE mode
- Wear appropriate ESD protection
- Check interlocks are functional

### 1. MCP-PMT Mounting

#### Physical Installation

1. **Prepare detector**:
   - Inspect MCP-PMT for damage
   - Check resistance between pins (should be ~10 MΩ)
   - Clean optical window if needed (isopropanol, lens paper)

2. **Mount to XY stage**:
   - Attach mounting bracket to stage platform
   - Secure MCP-PMT to bracket (avoid over-tightening)
   - Ensure optical window faces laser source
   - Verify mechanical stability

3. **Align optical axis**:
   - Position detector perpendicular to laser beam
   - Use alignment laser (low power) for initial positioning
   - Ensure beam will hit active area

#### Electrical Connection

1. **HV connection**:
   - **ENSURE HV SUPPLY IS OFF**
   - Connect HV cable to MCP-PMT input
   - Use appropriate HV-rated SHV/MHV connector
   - Secure connection, avoid strain on connector
   - Route cable to avoid kinks or sharp bends

2. **Signal output**:
   - Connect 50Ω coaxial cable (RG-58 or better)
   - Use BNC or SMA connector as appropriate
   - Connect to CAEN digitizer input channel
   - Ensure good ground connection

3. **Grounding**:
   - Connect detector housing to common ground
   - Verify single-point grounding to avoid ground loops

⚠️ **Photos needed**: See `docs/images/hardware/` for mounting photos

### 2. CAEN Digitizer Setup

1. **Install in rack/chassis**:
   - Secure digitizer in appropriate enclosure
   - Ensure adequate cooling/ventilation

2. **Power connection**:
   - Connect to appropriate power source
   - Verify voltage matches specification

3. **Data connection**:
   - USB connection to DAQ computer (V1742), OR
   - Optical link (DT5742)
   - Install drivers and software (see vendor documentation)

4. **Signal inputs**:
   - Connect MCP-PMT signal to input channel (typically CH0)
   - Connect trigger signal if using external trigger
   - Terminate unused channels with 50Ω terminators

5. **Configuration**:
   - Load configuration file: `WaveDumpConfig.txt` or `WaveDumpConfig_X742.txt`
   - Set threshold, trigger mode, record length
   - Test acquisition with test signal

### 3. Laser System Setup

⚠️ **Laser Safety Required** - Never look into beam, wear appropriate eye protection

1. **Position laser**:
   - Mount laser on stable optical table/platform
   - Ensure beam path is at appropriate height
   - Install beam blocks/curtains as needed

2. **Optical alignment**:
   - Install beam steering optics (mirrors, lenses)
   - Add focusing optics to control spot size
   - Use attenuators/ND filters for intensity control
   - Install beam splitter for monitoring (if needed)

3. **Trigger connection**:
   - Connect laser trigger output to digitizer trigger input
   - Or to MCP-PMT if self-triggering
   - Set appropriate trigger delay

4. **Safety interlocks**:
   - Connect to enclosure interlock system
   - Verify laser shuts down when enclosure is opened
   - Test emergency stop

5. **Initial alignment**:
   - Use low power setting
   - Use IR viewer card or camera for IR lasers
   - Center beam on MCP-PMT active area
   - Fine-tune with position scan

### 4. XY Translation Stage

1. **Mechanical setup**:
   - Mount stage to stable platform
   - Level the stage platform
   - Verify smooth motion across full range
   - Check for binding or irregular motion

2. **Controller connection**:
   - Connect stage to motor controller
   - Connect controller to DAQ computer (USB/RS232)
   - Install drivers and control software

3. **Homing**:
   - Run homing sequence to find reference position
   - Verify limit switches function correctly
   - Set software limits to protect hardware

4. **Motion testing**:
   - Execute test moves to verify responsiveness
   - Check for backlash or position errors
   - Ensure smooth acceleration/deceleration

## Calibration Procedures

### XY Stage Position Calibration

**Purpose**: Verify stage position accuracy and scale factors

**Procedure**:
1. Place calibration target (precision grid) on stage
2. Move to known positions on grid
3. Measure actual vs. commanded positions
4. Calculate scale factors: `actual_position / commanded_position`
5. Update software with correction factors
6. Record in [calibration-log.md](calibration-log.md)

**Acceptance**: Scale factors within 0.5% of unity (0.995 - 1.005)

### Digitizer Calibration

**Purpose**: Verify timing and amplitude accuracy

**Procedure**:
1. Connect precision pulse generator to input
2. Apply known amplitude pulses (e.g., 100 mV, 500 mV, 1 V)
3. Measure digitized amplitudes
4. Verify linearity (R² > 0.999)
5. Apply known frequency signal
6. Verify timing accuracy
7. Record results in [calibration-log.md](calibration-log.md)

**Acceptance**: 
- Amplitude accuracy: ± 2%
- Timing accuracy: ± 1 ns

### HV Supply Calibration

**Purpose**: Verify output voltage accuracy

⚠️ **High Voltage** - Use appropriate safety procedures and equipment

**Procedure**:
1. Connect calibrated HV meter to output
2. Set output to test voltages (e.g., 500 V, 1000 V, 1500 V)
3. Measure actual output voltage
4. Verify accuracy within specification
5. Check for ripple/noise
6. Record in [calibration-log.md](calibration-log.md)

**Acceptance**: Within ± 1% of set voltage, ripple < 10 mV pk-pk

### Laser Power Calibration

**Purpose**: Characterize laser output power vs. setting

**Procedure**:
1. Use calibrated power meter in beam path
2. Measure power at various settings
3. Create calibration curve: power vs. setting
4. Check stability over time (30 min warmup)
5. Record in [calibration-log.md](calibration-log.md)

**Acceptance**: Power stable to ± 5% after warmup

## Initial System Verification Checklist

Use this checklist after assembly or major maintenance:

- [ ] **Mechanical**
  - [ ] All components securely mounted
  - [ ] No loose cables or connectors
  - [ ] Optical path clear and aligned
  - [ ] Stage moves smoothly across full range
  
- [ ] **Electrical**
  - [ ] All power supplies connected and set correctly
  - [ ] All signal cables connected properly
  - [ ] Grounding verified (no ground loops)
  - [ ] HV connections secure and isolated
  
- [ ] **Safety**
  - [ ] Enclosure interlocks functional
  - [ ] Emergency stops accessible and functional
  - [ ] HV warning signs posted
  - [ ] Laser safety procedures in place
  - [ ] Eye protection available
  
- [ ] **Software**
  - [ ] Digitizer software installed and configured
  - [ ] Stage control software installed
  - [ ] Configuration files loaded
  - [ ] Data acquisition tested
  
- [ ] **Calibration**
  - [ ] XY stage position calibrated
  - [ ] Digitizer calibrated
  - [ ] HV supply verified
  - [ ] Laser power measured
  
- [ ] **Functional Tests**
  - [ ] Laser triggers digitizer correctly
  - [ ] MCP-PMT signals acquired properly
  - [ ] Stage motion controlled by software
  - [ ] Data files saved correctly

## Hardware Troubleshooting Guide

### No Signal from MCP-PMT

**Symptoms**: Digitizer shows no pulses or only noise

**Possible Causes**:
- HV not applied or too low
- Signal cable disconnected or faulty
- MCP-PMT damaged
- Laser not aligned or not firing
- Digitizer threshold too high

**Troubleshooting**:
1. Verify HV is on and at correct voltage
2. Check signal cable connections
3. Verify laser is firing (use IR card)
4. Lower digitizer threshold
5. Check MCP-PMT resistance (should be ~10 MΩ)

### Intermittent or Noisy Signal

**Symptoms**: Signal dropouts, excessive noise

**Possible Causes**:
- Poor cable connections
- Ground loop
- EMI from nearby equipment
- Bad digitizer channel

**Troubleshooting**:
1. Reseat all cable connections
2. Check grounding scheme
3. Move away from noise sources
4. Try different digitizer channel
5. Use better shielded cables

### Stage Not Moving

**Symptoms**: Stage doesn't respond to commands

**Possible Causes**:
- Controller not powered
- Communication error
- Software limits exceeded
- Mechanical obstruction
- Motor failure

**Troubleshooting**:
1. Check controller power and status LEDs
2. Verify USB/serial connection
3. Check software position limits
4. Manually check for mechanical binding
5. Try homing sequence
6. Restart controller and software

### Digitizer Not Triggering

**Symptoms**: No waveforms acquired

**Possible Causes**:
- Trigger threshold wrong
- Trigger source misconfigured
- No trigger signal
- Trigger cable issue

**Troubleshooting**:
1. Check trigger configuration in software
2. Lower trigger threshold
3. Verify trigger cable connected
4. Try different trigger source (self-trigger)
5. Check laser sync output

## Image References

⚠️ **TODO**: Add photos and diagrams to `docs/images/`:

- `hardware/system-overview.jpg` - Full system view
- `hardware/mcp-mounting.jpg` - MCP-PMT mounting detail
- `hardware/digitizer-connections.jpg` - CAEN digitizer cabling
- `hardware/laser-setup.jpg` - Laser system
- `hardware/xy-stage.jpg` - Translation stage
- `diagrams/wiring-diagram.png` - Complete wiring diagram
- `diagrams/optical-path.png` - Optical layout
- `diagrams/signal-flow.png` - Signal flow diagram

See [docs/images/README.md](images/README.md) for image guidelines.

## Equipment Maintenance Log

Track all maintenance activities in [maintenance-log.md](maintenance-log.md).

**Regular maintenance tasks**:
- Inspect cables and connectors monthly
- Clean optical components quarterly
- Verify calibrations quarterly
- Update firmware/software as needed
- Document any repairs or modifications

## Vendor Contact Information

| Vendor | Product | Contact | Website | Phone |
|--------|---------|---------|---------|-------|
| CAEN | Digitizers | ⚠️ TODO | www.caen.it | ⚠️ TODO |
| ⚠️ TODO | MCP-PMT | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |
| ⚠️ TODO | Laser | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |
| ⚠️ TODO | XY Stage | ⚠️ TODO | ⚠️ TODO | ⚠️ TODO |

⚠️ **Action Required**: Update with specific vendor information.

## Safety Summary

**ALWAYS observe these safety rules**:

🔴 **High Voltage**:
- Never work on HV system while powered
- Use insulated tools
- Discharge capacitors before servicing
- Post warning signs

🔴 **Laser**:
- Never look directly into beam
- Wear appropriate eye protection
- Ensure interlocks functional
- Use beam blocks
- Post laser safety signs

🔴 **Electrical**:
- Turn off power before servicing
- Verify with meter, don't assume
- Keep liquids away from electronics
- Ensure proper grounding

🔴 **Mechanical**:
- Keep clear of moving stage
- Don't exceed load ratings
- Ensure emergency stops accessible

See [test-procedures.md](test-procedures.md) for detailed safety procedures.

---

*Last Updated: 2026-01-15*
