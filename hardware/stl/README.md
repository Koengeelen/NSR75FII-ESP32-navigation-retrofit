# Publication-approved STL exports

These files are copies of project-specific STL exports from the private NSR75FII CAD workspace. The original local CAD directory was inspected read-only and was not modified.

Only triangulated STL meshes authorized by the project owner are published. No SolidWorks parts or assemblies, STEP/Parasolid files, Fusion/native design files, nTop/ANSYS projects, 3MF projects, PCB production files, or supplier-derived component models are included.

## Mesh manifest

Dimensions are the axis-aligned STL envelope in millimeters. Geometry checks were performed after merging duplicate STL vertices; all five meshes are watertight, consistently wound, and recognized as closed volumes.

| Published path | Private-source export | Envelope (mm) | Triangles | SHA-256 |
|---|---|---:|---:|---|
| `handlebar/handlebar-cover-screen-rev2.stl` | `HANDLEBAR COVER/HANDLEBAR_COVER_W_SCREEN_REV2.STL` | 170.4 x 33.5 x 104.8 | 248,470 | `609240a027cacc99db67a021377c49583ed56691432d143a77d67c1d2557f46c` |
| `handlebar/handlebar-cover-oled.stl` | `HANDLEBAR COVER/HANDLEBAR_COVER_W_OLED.STL` | 170.4 x 33.5 x 104.8 | 194,712 | `ffec773c6503a25db1cae4927e698495b6abf9f37d535e8589fcb3e5f8c91eff` |
| `handlebar/gps-antenna-cover.stl` | `HANDLEBAR COVER/GPS ANTENNA COVER.STL` | 27.2 x 21.8 x 1.5 | 2,400 | `a7b880988e9bf4ffb87bda22f050a3bbad8c800f967a9582730847b2c3054a36` |
| `handlebar/glass-protector.stl` | `HANDLEBAR COVER/GLASS_PROTECTOR.STL` | 35.5 x 0.5 x 20.9 | 68 | `2d44e1481e837b5ced5493b95d3ef05f3209b340839fe071bdd4ea8025221113` |
| `handlebar/5v-regulator-cover.stl` | `HANDLEBAR COVER/STLS/5V REGULATOR COVER.STL` | 65.0 x 19.0 x 30.5 | 8,506 | `2f1f09db858633f939600097af9278cfa9bc5822f1708f9fb7ad859a2962e489` |

## Preview gallery

The images below are off-screen renders of the published meshes, not AI-generated approximations or screenshots of native CAD.

### Handlebar and electronics

- [Screen cover revision 2](../../docs/images/hardware/handlebar-cover-screen-rev2.png)
- [OLED cover variant](../../docs/images/hardware/handlebar-cover-oled.png)
- [GPS antenna cover](../../docs/images/hardware/gps-antenna-cover.png)
- [Display glass protector](../../docs/images/hardware/glass-protector.png)
- [5 V regulator cover](../../docs/images/hardware/5v-regulator-cover.png)

## Important safety notes

- STL units are interpreted as millimeters based on the source design context and measured envelopes; STL itself does not encode units.
- Mesh validity does not prove dimensional accuracy, fit, manufacturability, material suitability, or service life.
- Printed handlebar/electronics parts require checks for visibility, control clearance, weather sealing, cable strain relief, vibration, fasteners, and safe failure behavior.
- No supports, orientation, layer height, material, infill, or printer profile is prescribed here.

See the repository-level [publication notice](../../NOTICE.md). No open-source license is granted by this snapshot.
