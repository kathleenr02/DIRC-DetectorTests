# Image Repository Documentation 📸

This directory contains images used in documentation and test results.

## Directory Structure

```
docs/images/
├── hardware/          # Photos and images of physical equipment
├── diagrams/          # System diagrams, wiring diagrams, schematics
│   └── source/        # Source files for diagrams (draw.io, etc.)
├── results/           # Test results, plots, data visualizations
└── archive/           # Historical images no longer in active use
```

## Image Guidelines

### Naming Conventions

Use descriptive, lowercase names with hyphens:
- `mcp-detector-mounted.jpg`
- `system-wiring-diagram.png`
- `laser-scan-results-2026-01-15.png`
- `xy-stage-calibration.jpg`

### File Formats

- **Photos**: JPG/JPEG (for equipment and setup photos)
- **Diagrams**: PNG or SVG (PNG for raster, SVG for vector graphics)
- **Plots**: PNG or PDF (PNG for web, PDF for publication quality)
- **Source files**: Keep original formats in `diagrams/source/`

### Quality Standards

- **Photos**: Minimum 1920x1080, well-lit, in-focus
- **Diagrams**: Clear labels, readable text (minimum 12pt), consistent style
- **Plots**: High DPI (300+ for publication), labeled axes, legends
- **Compression**: Balance quality vs. file size (< 5MB per image preferred)

## Directory Contents

### `hardware/`
⚠️ **TODO**: Add photos of:
- MCP-PMT detector mounting
- CAEN digitizer setup
- Laser system and optical path
- XY translation stage
- Full test stand assembly
- Close-ups of critical connections

### `diagrams/`
⚠️ **TODO**: Add diagrams for:
- System block diagram
- Wiring diagram (power, signal, control)
- Optical path layout
- Data flow diagram
- Network topology (if applicable)

### `diagrams/source/`
Store editable source files here:
- `.drawio` files (draw.io diagrams)
- `.svg` files (vector graphics sources)
- `.psd` files (Photoshop)
- Any other editable format

### `results/`
Store test result images:
- Laser scan heatmaps
- Gain curve plots
- Waveform captures
- Analysis plots from notebooks
- Summary visualizations

### `archive/`
Move outdated images here instead of deleting them:
- Old equipment photos after upgrades
- Superseded diagrams
- Historical test results

## Workflow for Adding New Images

1. **Capture/Create**: Take photo or create diagram
2. **Edit**: Crop, adjust, annotate as needed
3. **Name**: Use descriptive naming convention
4. **Save**: Save to appropriate subdirectory
5. **Source**: If diagram, save source file to `diagrams/source/`
6. **Commit**: Add to git with descriptive commit message
7. **Reference**: Link from relevant documentation

Example:
```bash
# Add a new hardware photo
git add docs/images/hardware/mcp-detector-mounted.jpg
git commit -m "Add photo of MCP detector in test stand"
```

## Git LFS Setup (Optional)

For large image files, consider using Git LFS:

```bash
# Install Git LFS
git lfs install

# Track image files
git lfs track "*.jpg"
git lfs track "*.png"
git lfs track "*.pdf"

# Commit .gitattributes
git add .gitattributes
git commit -m "Configure Git LFS for images"
```

## Current Image Inventory

| Image | Location | Description | Status |
|-------|----------|-------------|--------|
| System wiring diagram | diagrams/ | Overall system connections | ⚠️ TODO |
| MCP mounting | hardware/ | MCP-PMT in test stand | ⚠️ TODO |
| CAEN digitizer | hardware/ | Digitizer connections | ⚠️ TODO |
| Laser system | hardware/ | Laser and optics | ⚠️ TODO |
| XY stage | hardware/ | Translation stage setup | ⚠️ TODO |
| Optical path | diagrams/ | Laser beam path | ⚠️ TODO |
| Block diagram | diagrams/ | System overview | ⚠️ TODO |

## Design Guidelines

### For Diagrams
- Use consistent colors and symbols
- Include legends and labels
- Export at high resolution (300 DPI minimum)
- Keep source files for future edits
- Use standard symbols for electronics

### For Photos
- Use consistent lighting
- Include scale reference when helpful (ruler, coin)
- Capture from multiple angles for complex setups
- Annotate with arrows/labels if needed
- Keep background clean and uncluttered

### For Result Plots
- Clear axis labels with units
- Readable legends
- Consistent color schemes
- Include date and run number in filename
- Export both PNG (for docs) and PDF (for papers)

## Maintenance Tasks

- [ ] Review archive quarterly and remove truly obsolete images
- [ ] Update inventory table as images are added
- [ ] Ensure all diagrams have corresponding source files
- [ ] Compress large files if needed
- [ ] Update links in documentation if images move

## Attribution and Licensing

- Equipment photos: Internal use, lab property
- Diagrams: Created by team members unless noted
- Vendor images: Include attribution and check licensing
- Publication figures: Check journal copyright policies

## Recommended Tools

**Photo Editing**:
- GIMP (free, cross-platform)
- Photoshop
- Preview (macOS) for quick edits

**Diagram Creation**:
- draw.io / diagrams.net (free, web-based)
- Inkscape (free, vector graphics)
- Visio
- OmniGraffle (macOS)

**Plot Generation**:
- Matplotlib (Python)
- ROOT (particle physics)
- MATLAB
- Origin

**Annotation**:
- Annotate images with arrows, text, highlights
- Use consistent style across all annotated images

---

*Last Updated: 2026-01-15*
