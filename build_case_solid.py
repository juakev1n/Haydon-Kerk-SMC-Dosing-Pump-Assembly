"""
Parametric B-Rep Solid CAD Generator (V2.0) — Haydon Kerk 43F4K & SMC Metering Pump Enclosure
(Closed-Loop V3.4) — Designed for Autodesk Fusion 360 (.STEP) & Bambu Lab A1 mini (.STL).

V2.0 updates per user hardware photos & red sketch:
  - Upper_Motor_Housing: EXACT 54.0 x 74.6 mm footprint matching OEM steel plate (zero overhang!),
    OPEN TOP at Z = +75.0 so the OEM steel plate itself acts as the top lid.
  - Lower_Console_Body & Bottom_Service_Lid: STRICTLY FLUSH at Y = [-72.6, +2.0] (74.6 mm width)
    and rear wall X = +52.1 mm — extended only in length (-X to -92.0) & height (Z to -68.0).
  - Pure Build123d 0.12.0 + OpenCASCADE 7.9.3.1.1 solid B-Rep (zero mesh triangles).
"""

import json
import math
import os
from pathlib import Path

from build123d import (
    Box,
    BuildSketch,
    Circle,
    Compound,
    Cylinder,
    Locations,
    Plane,
    Polygon,
    Pos,
    Rectangle,
    RectangleRounded,
    Rot,
    SlotOverall,
    export_step,
    export_stl,
    extrude,
)

# ==============================================================================
# 1. CENTRALIZED PARAMETRIC TABLE (V2.0 — edit here & re-run)
# ==============================================================================
PARAMS = {
    # Global wall & FDM tolerances (Bambu Lab A1 mini, 0.4 mm nozzle)
    "WALL_T_P1": 2.0,         # Upper Motor Housing wall (matches OEM Ver cũ 54x74.6 -> 50x70.6 inner)
    "WALL_T": 2.2,            # Lower Console Body wall (inner Y width = 70.2 mm)
    "DECK_T": 2.5,            # Bottom floor deck of Part 1
    "LID_T": 3.0,             # Part 3 bottom tray thickness (0.8 mm solid floor under 2.2 mm magnet pocket)
    "LIP_H": 2.2,             # Interlocking perimeter alignment lip height
    "LIP_T": 1.8,             # Alignment lip wall thickness
    "FIT_CLEAR": 0.25,        # Radial FDM slip clearance
    "OUTER_FILLET_R": 2.0,    # Subtle rounded vertical/outer corners

    # Shared envelope in Assembly Coordinates (mm)
    # Exact OEM footprint from Case_Amatek 43F4K.3mf: X in [-1.9, 52.1], Y in [-72.6, 2.0]
    "X_MIN_P1": -1.9,
    "X_MAX": 52.1,            # Flush rear wall (+X) — NO overhang past steel plate!
    "X_MIN_P2": -92.0,        # Extended forward along -X (total length = 144.1 mm)
    "Y_MIN": -72.6,           # Exact OEM width = 74.6 mm (strictly flush, NO widening!)
    "Y_MAX": 2.0,
    "Z_P1_TOP": 75.0,         # OPEN TOP at Z = +75.0 (72.5 mm clear above Z = 2.5 deck)
    "Z_SEAM_BOT": -70.0,      # +5 mm skirt drop vs V2.2 so 44 mm NXD-211 LEDs clear A4988 & MOSFET!
    "Z_BOT": -73.0,           # Exterior bottom face (Case 3 stays 100% compatible!)
    "SLANT_TOP_X": -42.0,     # 45° slant from (-92.0, -50.0) to (-42.0, 0.0) -> z - x = 42.0

    # OEM 3 Mounting Pillars (preserved EXACT from Case_Amatek 43F4K.3mf)
    "PILLARS": [
        (3.20, -3.20),
        (45.30, -3.20),
        (10.20, -67.80),
    ],
    "PILLAR_BOSS_D": 9.40,
    "PILLAR_BORE_D": 6.40,
    "PILLAR_CBORE_D": 7.60,
    "PILLAR_CBORE_DEPTH": 6.10,   # Counterbore at BOTTOM (Z=0..6.1) for pillar tip nuts/washers

    # Centered motor / STL_3 position inside 50.0 x 70.6 mm Part 1 cavity
    # Verified on real STL_3 mesh: P1=+2.53, P2=+3.08, P3=+3.07 mm; walls=[+1.50,+1.50,+3.85,+10.25] mm
    "MOTOR_CENTER": (25.10, -38.50),

    # Part 1 <-> Part 2 top seating opening (clear of P1..P3 & 4 upper magnets)
    "TOP_OPEN_X": (7.5, 42.5),
    "TOP_OPEN_Y": (-62.0, -8.5),

    # Twin separated wire pass-throughs (inside Part 1 lip inner edge X:[9.55, 40.45], Y:[-59.95, -10.55])
    "WIRE_PWR_XY": (32.0, -51.5),
    "WIRE_PWR_D": 14.0,       # Motor (4) + SMC valve (2) + spares (+1.45 mm margin inside lip!)
    "WIRE_I2C_XY": (16.5, -22.0),
    "WIRE_I2C_D": 9.0,        # AS5600 I2C (5 wires, isolated from motor wires)

    # Magnet pockets: Ø5 x 2 mm Neodymium discs (total 20 pcs = 4 pairs top + 6 pairs bottom)
    "MAG_D": 5.20,
    "MAG_DEPTH": 2.20,
    "MAG_BOSS_D_UP": 8.40,
    "MAG_BOSS_D_LO": 8.00,
    "MAG_BOSS_H": 5.50,
    "MAG_UPPER_XY": [
        (47.0, -14.0),
        (47.0, -64.0),
        (2.5, -53.0),
        (2.5, -18.0),
    ],
    "MAG_LOWER_XY": [
        (47.0, -3.8),
        (47.0, -66.8),
        (-15.0, -3.8),
        (-15.0, -66.8),
        (-87.0, -3.8),
        (-87.0, -66.8),
    ],

    # HMI on 45° slanted face (u upward along slant 0..70.71, v across Y from Y_MID = -35.3)
    "HMI_ROW_TOP_U": 48.0,
    "HMI_LED_U": 56.5,        # Lifted +4 mm vs 52.5 so BOTH 44 mm NXD-211 LEDs + wire tails clear A4988 cleanly!
    "HMI_ROW_BOT_U": 18.5,
    "LED_OFFSET_V": 24.0,
    "LED_BORE_D": 9.80,       # Slip fit for Ø9.4 mm NXD-211 dome (3 mm protrusion)
    "LED_REAR_D": 12.10,      # Rear seating counterbore for Ø11.7 mm black body (leaves 1.1 mm front stop lip)
    "LED_FRONT_LIP": 1.10,

    # OLED GM009605 (caliper: 24.7x27.0 PCB, 24.7x17.0 protruding glass, hot-glue rear mount)
    "OLED_WIN_W": 25.10,      # Along v (Y) — +0.4 mm slip fit for 24.7 mm glass
    "OLED_WIN_H": 17.40,      # Along u (slant) — +0.4 mm slip fit for 17.0 mm glass
    "OLED_BEZEL_W": 27.20,
    "OLED_BEZEL_H": 19.50,
    "OLED_BEZEL_RECESS": 0.50,
    "OLED_PCB_W": 25.20,
    "OLED_PCB_H": 27.50,
    "OLED_PCB_FRONT_WALL": 1.90,  # Solid 1.40 mm bezel step behind 0.50 mm outer recess
    "OLED_CRADLE_WALL": 2.00,
    "OLED_CRADLE_DEPTH": 4.20,

    # E-STOP Cherry MX mechanical keycap switch (14x14 snap-in, local 1.5 mm plate)
    "ESTOP_V": -17.0,
    "ESTOP_CUT": 14.05,
    "ESTOP_WELL": 20.40,
    "ESTOP_WELL_RECESS": 0.70,
    "ESTOP_PLATE_T": 1.50,

    # EC11 Rotary Encoder (recessed circular dial well + anti-rotation slot)
    "EC11_V": 17.0,
    "EC11_BORE_D": 7.40,      # +0.4 mm compensation on 45° slant for M7 thread
    "EC11_WELL_D": 21.0,
    "EC11_WELL_RECESS": 0.80,

    # Rear I/O Panel (+X = 52.1): DC-005 24V Barrel Jack (rectangular!) + Arduino Nano USB-C
    "DC005_Y": -7.5,          # Shifted up-Y & up-Z to clear raised PCB 4x6 (9.0 mm standoffs) + wires
    "DC005_Z": -18.0,
    "DC005_RECESS_W": 11.50,  # Outer rounded rectangular boot clearance (Y)
    "DC005_RECESS_H": 13.50,  # Outer rounded rectangular boot clearance (Z)
    "DC005_RECESS_DEPTH": 0.60,
    "DC005_BODY_W": 9.50,     # Y — +0.5 mm FDM slip fit on 9x11 body
    "DC005_BODY_H": 11.50,    # Z — +0.5 mm FDM slip fit on 9x11 body
    "DC005_BODY_LEN": 13.00,  # X inward from inner wall
    "USBC_Y": -35.3,          # Aligned directly with PCB_NANO center Y (centered on 4x6!)
    "USBC_Z": -43.7,          # Caliper: 21.3 + 5.0 = 26.3 mm above Z_SEAM_BOT (-70.0) -> -43.7 mm!
    "USBC_SLOT_W": 12.50,
    "USBC_SLOT_H": 7.50,
    "USBC_RECESS_W": 15.80,
    "USBC_RECESS_H": 10.60,
    "USBC_RECESS_DEPTH": 0.80,

    # Integrated Board Standoffs on Part 3 (3-zone flat layout — zero stacking, zero magnet conflict)
    # Format: (center_x, center_y, board_w_x, board_h_y, hole_dx, hole_dy, height, boss_d, pilot_d, pattern)
    "PCB_NANO":  (18.0, -35.3, 60.0, 40.0, 55.0, 35.0, 9.0, 5.2, 1.75, "4_corner"),  # M2 screws, +5 mm taller!
    "A4988_SHD": (-40.5, -44.0, 42.0, 42.0, 36.0, 36.0, 3.5, 6.2, 2.8, "4_corner"),  # X:[-61.5, -19.5], Y:[-65.0, -23.0]
    "MOSFET":    (-39.0, -11.5, 34.0, 17.0, 29.0, 12.0, 3.5, 5.4, 2.3, "4_corner"),  # X:[-56.0, -22.0], Y:[-20.0, -3.0]
    "XL4015":    (-75.0, -35.3, 24.0, 54.0, 19.0, 34.7, 3.5, 5.6, 2.6, "diag_main"), # V2.5 HW-64: dy=34.7 (+2.2 mm fix), c2c diag=39.56 mm!

    # Anti-slip rubber feet pockets on Z = -68.0 (offset clear of 6 magnet pockets & intake vents)
    "FOOT_D": 10.40,
    "FOOT_DEPTH": 1.00,
    "FOOT_XY": [
        (36.0, -10.0),
        (36.0, -60.6),
        (-76.0, -10.0),
        (-76.0, -60.6),
    ],
}

Y_MID = (PARAMS["Y_MIN"] + PARAMS["Y_MAX"]) / 2.0  # -35.3 mm
SQRT2 = math.sqrt(2.0)
S = 1.0 / SQRT2

# 45° slanted face coordinate frame:
#   local X = v (along +Y, centered at Y_MID = -35.3)
#   local Y = u (upward along 45° slant, 0 at front edge (-92.0, -50.0))
#   local Z = depth INWARD into enclosure (+s, 0, -s)
SLANT_PLANE = Plane(
    origin=(PARAMS["X_MIN_P2"], Y_MID, -50.0),
    x_dir=(0.0, 1.0, 0.0),
    z_dir=(S, 0.0, -S),
)

OUT_DIR = Path(os.environ.get("CASE_OUT_DIR", "."))


# ==============================================================================
# 2. HELPER FUNCTIONS
# ==============================================================================
def Circle_d(dia):
    return Circle(dia / 2.0)


def rounded_box_prism(x0, x1, y0, y1, z0, z1, r=0.0):
    cx, cy = (x0 + x1) / 2.0, (y0 + y1) / 2.0
    w, h = x1 - x0, y1 - y0
    dz = z1 - z0
    with BuildSketch(Plane.XY.offset(z0)) as sk:
        with Locations((cx, cy)):
            if r > 0.0:
                RectangleRounded(w, h, radius=r)
            else:
                Rectangle(w, h)
    return extrude(sk.sketch, amount=dz)


def console_xz_prism(y0, y1, inset=0.0):
    """Extrude side-view console profile along Y in [y0, y1].
    Outer slant passes through (-92, -50) -> (-42, 0): z - x = 42.0.
    """
    t = inset
    x_front = PARAMS["X_MIN_P2"] + t
    x_rear = PARAMS["X_MAX"] - t
    z_bot = PARAMS["Z_SEAM_BOT"] + t
    z_top = -t
    z_x_diff = 42.0 - t * SQRT2
    z_nose = x_front + z_x_diff
    x_slant_top = z_top - z_x_diff

    pts_xz = [
        (x_front, z_bot),
        (x_rear, z_bot),
        (x_rear, z_top),
        (x_slant_top, z_top),
        (x_front, z_nose),
    ]
    # Check: z_dir x x_dir = (0,-1,0) x (1,0,0) = (0,0,+1) -> sketch (x,y) = world (+X, +Z)
    xz_plane = Plane(origin=(0.0, y1, 0.0), x_dir=(1.0, 0.0, 0.0), z_dir=(0.0, -1.0, 0.0))
    with BuildSketch(xz_plane) as sk:
        Polygon(*pts_xz, align=None)
    return extrude(sk.sketch, amount=(y1 - y0))


def make_vertical_mag_pocket(xy, z_face, face_up=True):
    """Cylinder cutter for Ø5x2 mm magnet pocket cutting INTO the solid from z_face.
    - face_up=True  -> pocket opens upward at z_face, cuts DOWN into solid below [z_face - h, z_face + 0.2]
    - face_up=False -> pocket opens downward at z_face, cuts UP into solid above [z_face - 0.2, z_face + h]
    """
    d = PARAMS["MAG_D"]
    h = PARAMS["MAG_DEPTH"]
    ov = 0.2
    if face_up:
        z_bot, z_top = z_face - h, z_face + ov
    else:
        z_bot, z_top = z_face - ov, z_face + h
    cz = (z_bot + z_top) / 2.0
    ch = z_top - z_bot
    with Locations(Pos(xy[0], xy[1], cz)):
        return Cylinder(d / 2.0, ch)


# ==============================================================================
# 3. PART 1 — UPPER MOTOR HOUSING (OPEN TOP — OEM Steel Plate acts as Top Lid!)
# ==============================================================================
def build_part1_upper():
    p = PARAMS
    w = p["WALL_T_P1"]
    r_out = p["OUTER_FILLET_R"]
    r_in = max(0.6, r_out - w)

    x0, x1 = p["X_MIN_P1"], p["X_MAX"]
    y0, y1 = p["Y_MIN"], p["Y_MAX"]
    z_top = p["Z_P1_TOP"]

    # Main outer shell — OPEN TOP (cavity cuts straight up through Z = z_top + 1.0!)
    shell = rounded_box_prism(x0, x1, y0, y1, 0.0, z_top, r=r_out)
    cavity = rounded_box_prism(x0 + w, x1 - w, y0 + w, y1 - w, p["DECK_T"], z_top + 2.0, r=r_in)
    part = shell - cavity

    # Downward interlocking alignment lip (inset 0.25 mm inside Part 2 top opening)
    ox0, ox1 = p["TOP_OPEN_X"]
    oy0, oy1 = p["TOP_OPEN_Y"]
    lip_o_x0, lip_o_x1 = ox0 + p["FIT_CLEAR"], ox1 - p["FIT_CLEAR"]
    lip_o_y0, lip_o_y1 = oy0 + p["FIT_CLEAR"], oy1 - p["FIT_CLEAR"]
    lip_outer = rounded_box_prism(lip_o_x0, lip_o_x1, lip_o_y0, lip_o_y1, -p["LIP_H"], 0.2, r=3.0)
    lip_inner = rounded_box_prism(
        lip_o_x0 + p["LIP_T"], lip_o_x1 - p["LIP_T"],
        lip_o_y0 + p["LIP_T"], lip_o_y1 - p["LIP_T"],
        -p["LIP_H"] - 0.5, 0.5, r=1.5
    )
    part = part + (lip_outer - lip_inner)

    # Clip helper to keep bosses flush inside outer walls
    inner_clip = rounded_box_prism(x0 + 0.05, x1 - 0.05, y0 + 0.05, y1 - 0.05, 0.0, z_top, r=r_out)

    # 3 OEM mounting pillar sleeves (full height Z=0..75, open top meets steel plate)
    for px, py in p["PILLARS"]:
        boss = Pos(px, py, z_top / 2.0) * Cylinder(p["PILLAR_BOSS_D"] / 2.0, z_top)
        part = part + (boss & inner_clip)

    # 4 reinforced bottom magnet bosses (Z=0..MAG_BOSS_H)
    for mx, my in p["MAG_UPPER_XY"]:
        boss = Pos(mx, my, p["MAG_BOSS_H"] / 2.0) * Cylinder(p["MAG_BOSS_D_UP"] / 2.0, p["MAG_BOSS_H"])
        part = part + (boss & inner_clip)

    # --- SUBTRACTIONS ---
    # 1. Pillar through bores + BOTTOM counterbores (Z=0..6.1) for threaded pillar tip nuts/washers
    for px, py in p["PILLARS"]:
        bore = Pos(px, py, z_top / 2.0) * Cylinder(p["PILLAR_BORE_D"] / 2.0, z_top + 2.0)
        cbore = Pos(px, py, p["PILLAR_CBORE_DEPTH"] / 2.0 - 0.5) * Cylinder(
            p["PILLAR_CBORE_D"] / 2.0, p["PILLAR_CBORE_DEPTH"] + 1.0
        )
        part = part - bore - cbore

    # 2. Twin separated wire grommet pass-throughs on bottom deck
    for (wx, wy), wd in [(p["WIRE_PWR_XY"], p["WIRE_PWR_D"]), (p["WIRE_I2C_XY"], p["WIRE_I2C_D"])]:
        part = part - (Pos(wx, wy, p["DECK_T"] / 2.0) * Cylinder(wd / 2.0, p["DECK_T"] + 2.0))

    # 3. 4× downward-facing magnet pockets (Ø5.2 x 2.2 deep at Z=0.0)
    for mxy in p["MAG_UPPER_XY"]:
        part = part - make_vertical_mag_pocket(mxy, 0.0, face_up=False)

    part.label = "Upper_Motor_Housing"
    return part


# ==============================================================================
# 4. PART 2 — LOWER CONSOLE BODY (Strictly flush 74.6 mm wide, 45° Luxury HMI)
# ==============================================================================
def build_part2_lower():
    p = PARAMS
    w = p["WALL_T"]
    y0, y1 = p["Y_MIN"], p["Y_MAX"]

    outer = console_xz_prism(y0, y1, inset=0.0)
    cavity_raw = console_xz_prism(y0 + w, y1 - w, inset=w)
    cavity_open = Box(
        (p["X_MAX"] - w) - (p["X_MIN_P2"] + w),
        (y1 - w) - (y0 + w),
        6.0,
    )
    cavity_open = Pos(
        ((p["X_MAX"] - w) + (p["X_MIN_P2"] + w)) / 2.0,
        Y_MID,
        p["Z_SEAM_BOT"],
    ) * cavity_open
    part = outer - (cavity_raw + cavity_open)

    inner_clip = console_xz_prism(y0 + 0.05, y1 - 0.05, inset=0.05)

    # 4× Upper magnet bosses under top deck
    for mx, my in p["MAG_UPPER_XY"]:
        boss = Pos(mx, my, -p["MAG_BOSS_H"] / 2.0) * Cylinder(p["MAG_BOSS_D_UP"] / 2.0, p["MAG_BOSS_H"])
        part = part + (boss & inner_clip)

    # 6× Lower magnet bosses sitting at bottom mating plane Z = Z_SEAM_BOT
    for mx, my in p["MAG_LOWER_XY"]:
        boss = Pos(mx, my, p["Z_SEAM_BOT"] + p["MAG_BOSS_H"] / 2.0) * Cylinder(
            p["MAG_BOSS_D_LO"] / 2.0, p["MAG_BOSS_H"]
        )
        part = part + (boss & inner_clip)

    # Internal precision OLED rear cradle (screwless nest on 45° wall)
    u_top = p["HMI_ROW_TOP_U"]
    cw_in, ch_in = p["OLED_PCB_W"], p["OLED_PCB_H"]
    cw_out = cw_in + 2.0 * p["OLED_CRADLE_WALL"]
    ch_out = ch_in + 2.0 * p["OLED_CRADLE_WALL"]
    cradle_depth = p["OLED_PCB_FRONT_WALL"] + p["OLED_CRADLE_DEPTH"]
    with BuildSketch(SLANT_PLANE.offset(0.0)) as sk_c_out:
        with Locations((0.0, u_top)):
            Rectangle(cw_out, ch_out)
    cradle_outer = extrude(sk_c_out.sketch, amount=cradle_depth)
    with BuildSketch(SLANT_PLANE.offset(p["OLED_PCB_FRONT_WALL"])) as sk_c_in:
        with Locations((0.0, u_top)):
            Rectangle(cw_in, ch_in)
    cradle_inner = extrude(sk_c_in.sketch, amount=cradle_depth + 2.0)
    with BuildSketch(SLANT_PLANE.offset(p["OLED_PCB_FRONT_WALL"])) as sk_hdr:
        with Locations((0.0, u_top + ch_in / 2.0 + 0.5)):
            Rectangle(14.0, 5.0)
    cradle_hdr_slot = extrude(sk_hdr.sketch, amount=cradle_depth + 2.0)
    part = part + (cradle_outer - cradle_inner - cradle_hdr_slot)

    # Internal DC-005 rectangular retention cradle on +X rear wall with 45° support-free gusset
    dc_y, dc_z = p["DC005_Y"], p["DC005_Z"]
    dc_wall = 2.0
    dc_out_y = p["DC005_BODY_W"] + 2.0 * dc_wall
    dc_out_z = p["DC005_BODY_H"] + 2.0 * dc_wall
    dc_len = p["DC005_BODY_LEN"]
    dc_x_inner = p["X_MAX"] - w
    dc_cradle_outer = Pos(dc_x_inner - dc_len / 2.0, dc_y, dc_z) * Box(dc_len, dc_out_y, dc_out_z)
    gusset_xz = Plane(origin=(0.0, dc_y + dc_out_y / 2.0, 0.0), x_dir=(1.0, 0.0, 0.0), z_dir=(0.0, -1.0, 0.0))
    with BuildSketch(gusset_xz) as sk_g:
        Polygon(
            (dc_x_inner, dc_z - dc_out_z / 2.0),
            (dc_x_inner - dc_len, dc_z - dc_out_z / 2.0),
            (dc_x_inner, dc_z - dc_out_z / 2.0 - dc_len),
            align=None,
        )
    dc_gusset = extrude(sk_g.sketch, amount=dc_out_y)
    dc_cradle_inner = Pos(dc_x_inner - dc_len / 2.0 - 0.5, dc_y, dc_z) * Box(
        dc_len + 2.0, p["DC005_BODY_W"], p["DC005_BODY_H"]
    )
    part = part + ((dc_cradle_outer + dc_gusset) - dc_cradle_inner)

    # --- SUBTRACTIONS ---
    # 1. Top seating opening below Part 1
    ox0, ox1 = p["TOP_OPEN_X"]
    oy0, oy1 = p["TOP_OPEN_Y"]
    top_open = rounded_box_prism(ox0, ox1, oy0, oy1, -w - 1.0, 1.0, r=3.0)
    part = part - top_open

    # 2. 4× upward-facing upper magnet pockets at Z = 0.0
    for mxy in p["MAG_UPPER_XY"]:
        part = part - make_vertical_mag_pocket(mxy, 0.0, face_up=True)

    # 3. 6× downward-facing lower magnet pockets at Z = Z_SEAM_BOT
    for mxy in p["MAG_LOWER_XY"]:
        part = part - make_vertical_mag_pocket(mxy, p["Z_SEAM_BOT"], face_up=False)

    # 4. HMI Cutouts on 45° Slant Face
    # 4a. OLED GM009605 (solid 1.40 mm bezel behind 0.60 mm decorative recess)
    with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_oled_bezel:
        with Locations((0.0, u_top)):
            RectangleRounded(p["OLED_BEZEL_W"], p["OLED_BEZEL_H"], radius=1.2)
    part = part - extrude(sk_oled_bezel.sketch, amount=p["OLED_BEZEL_RECESS"] + 0.5)
    with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_oled_win:
        with Locations((0.0, u_top)):
            RectangleRounded(p["OLED_WIN_W"], p["OLED_WIN_H"], radius=0.6)
    part = part - extrude(sk_oled_win.sketch, amount=p["OLED_PCB_FRONT_WALL"] + 2.0)
    part = part - cradle_inner - cradle_hdr_slot

    # 4b. 2× NXD-211 12V LEDs (Ø9.8 mm front bore for Ø9.4 dome + Ø12.1 rear counterbore leaving 1.1 mm stop lip)
    u_led = p["HMI_LED_U"]
    for v_led in (-p["LED_OFFSET_V"], +p["LED_OFFSET_V"]):
        with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_lh:
            with Locations((v_led, u_led)):
                Circle_d(p["LED_BORE_D"])
        part = part - extrude(sk_lh.sketch, amount=w + 4.0)
        with BuildSketch(SLANT_PLANE.offset(p["LED_FRONT_LIP"])) as sk_lr:
            with Locations((v_led, u_led)):
                Circle_d(p["LED_REAR_D"])
        part = part - extrude(sk_lr.sketch, amount=w + 2.0)

    # 4c. E-STOP Cherry MX switch (outer recessed well + 14.05x14.05 snap-in + local 1.50 mm latch plate)
    u_bot = p["HMI_ROW_BOT_U"]
    ev = p["ESTOP_V"]
    with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_es_well:
        with Locations((ev, u_bot)):
            RectangleRounded(p["ESTOP_WELL"], p["ESTOP_WELL"], radius=1.4)
    part = part - extrude(sk_es_well.sketch, amount=p["ESTOP_WELL_RECESS"] + 0.5)
    with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_es_cut:
        with Locations((ev, u_bot)):
            Rectangle(p["ESTOP_CUT"], p["ESTOP_CUT"])
    part = part - extrude(sk_es_cut.sketch, amount=w + 5.0)
    mx_step_start = p["ESTOP_WELL_RECESS"] + p["ESTOP_PLATE_T"]
    if mx_step_start < w + 0.1:
        with BuildSketch(SLANT_PLANE.offset(mx_step_start)) as sk_es_in:
            with Locations((ev, u_bot)):
                Rectangle(p["ESTOP_CUT"] + 3.6, p["ESTOP_CUT"] + 3.6)
        part = part - extrude(sk_es_in.sketch, amount=4.0)

    # 4d. EC11 Rotary Encoder (recessed circular dial well + Ø7.20 bore + anti-rotation slot)
    cv = p["EC11_V"]
    with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_ec_well:
        with Locations((cv, u_bot)):
            Circle_d(p["EC11_WELL_D"])
    part = part - extrude(sk_ec_well.sketch, amount=p["EC11_WELL_RECESS"] + 0.5)
    with BuildSketch(SLANT_PLANE.offset(-0.5)) as sk_ec_bore:
        with Locations((cv, u_bot)):
            Circle_d(p["EC11_BORE_D"])
    part = part - extrude(sk_ec_bore.sketch, amount=w + 4.0)
    with BuildSketch(SLANT_PLANE.offset(p["EC11_WELL_RECESS"] + 1.0)) as sk_ec_tab:
        with Locations((cv, u_bot - 6.0)):
            Rectangle(3.2, 1.8)
    part = part - extrude(sk_ec_tab.sketch, amount=3.5)

    # 5. Rear I/O Panel (+X = 52.1): DC-005 rectangular cutout (9.3x11.3) + Arduino Nano USB-C
    rear_plane = Plane(origin=(p["X_MAX"], 0.0, 0.0), x_dir=(0.0, 1.0, 0.0), z_dir=(1.0, 0.0, 0.0))
    with BuildSketch(rear_plane.offset(0.5)) as sk_dc_b:
        with Locations((dc_y, dc_z)):
            RectangleRounded(p["DC005_RECESS_W"], p["DC005_RECESS_H"], radius=1.0)
    part = part - extrude(sk_dc_b.sketch, amount=-(p["DC005_RECESS_DEPTH"] + 0.5))
    with BuildSketch(rear_plane.offset(0.5)) as sk_dc_h:
        with Locations((dc_y, dc_z)):
            Rectangle(p["DC005_BODY_W"], p["DC005_BODY_H"])
    part = part - extrude(sk_dc_h.sketch, amount=-(w + 2.0))

    uy, uz = p["USBC_Y"], p["USBC_Z"]
    with BuildSketch(rear_plane.offset(0.5)) as sk_usb_r:
        with Locations((uy, uz)):
            RectangleRounded(p["USBC_RECESS_W"], p["USBC_RECESS_H"], radius=3.0)
    part = part - extrude(sk_usb_r.sketch, amount=-(p["USBC_RECESS_DEPTH"] + 0.5))
    with BuildSketch(rear_plane.offset(0.5)) as sk_usb_s:
        with Locations((uy, uz)):
            SlotOverall(p["USBC_SLOT_W"], p["USBC_SLOT_H"])
    part = part - extrude(sk_usb_s.sketch, amount=-(w + 2.5))

    # 6. Side Exhaust Convection Louvers (both -Y and +Y walls in A4988 middle zone)
    slot_centers = [-54.0, -47.5, -41.0, -34.5, -28.0]
    for side_y, ext_amt in [(p["Y_MIN"] - 0.5, -(w + 1.5)), (p["Y_MAX"] + 0.5, (w + 1.5))]:
        sp = Plane(origin=(0.0, side_y, 0.0), x_dir=(1.0, 0.0, 0.0), z_dir=(0.0, -1.0, 0.0))
        with BuildSketch(sp) as sk_v:
            for sx in slot_centers:
                with Locations((sx, -49.0)):
                    SlotOverall(16.0, 2.6, rotation=90)
        part = part - extrude(sk_v.sketch, amount=ext_amt)

    # 7. Discrete fingernail pry notch at rear bottom center for easy magnetic lid removal
    pry = Box(3.0, 14.0, 2.0)
    part = part - (Pos(p["X_MAX"] - 0.5, Y_MID, p["Z_SEAM_BOT"] + 0.8) * pry)

    part.label = "Lower_Console_Body"
    return part


# ==============================================================================
# 5. PART 3 — BOTTOM SERVICE LID (Magnetic Tray + 16 Integrated Board Standoffs)
# ==============================================================================
def build_part3_lid():
    p = PARAMS
    w = p["WALL_T"]
    x0, x1 = p["X_MIN_P2"], p["X_MAX"]
    y0, y1 = p["Y_MIN"], p["Y_MAX"]
    z_bot, z_seam = p["Z_BOT"], p["Z_SEAM_BOT"]

    plate = rounded_box_prism(x0, x1, y0, y1, z_bot, z_seam, r=p["OUTER_FILLET_R"])

    # Upward perimeter locating lip notched cleanly around the 6 lower magnet bosses
    li_x0, li_x1 = x0 + w + p["FIT_CLEAR"], x1 - w - p["FIT_CLEAR"]
    li_y0, li_y1 = y0 + w + p["FIT_CLEAR"], y1 - w - p["FIT_CLEAR"]
    lip_o = rounded_box_prism(li_x0, li_x1, li_y0, li_y1, z_seam, z_seam + p["LIP_H"], r=1.5)
    lip_i = rounded_box_prism(
        li_x0 + p["LIP_T"], li_x1 - p["LIP_T"],
        li_y0 + p["LIP_T"], li_y1 - p["LIP_T"],
        z_seam - 0.5, z_seam + p["LIP_H"] + 0.5, r=1.0
    )
    lip = lip_o - lip_i
    for mx, my in p["MAG_LOWER_XY"]:
        notch = Pos(mx, my, z_seam + p["LIP_H"] / 2.0) * Cylinder(p["MAG_BOSS_D_LO"] / 2.0 + 0.45, p["LIP_H"] + 2.0)
        lip = lip - notch

    part = plate + lip

    # Integrated board mounting standoffs (14 total: 4 PCB + 4 A4988 + 4 MOSFET + 2 diagonal XL4015)
    def standoff_offsets(dx, dy, pattern):
        if pattern == "diag_main":
            return [(-dx / 2.0, -dy / 2.0), (+dx / 2.0, +dy / 2.0)]
        return [
            (-dx / 2.0, -dy / 2.0),
            (-dx / 2.0, +dy / 2.0),
            (+dx / 2.0, -dy / 2.0),
            (+dx / 2.0, +dy / 2.0),
        ]

    standoff_specs = [p["PCB_NANO"], p["A4988_SHD"], p["MOSFET"], p["XL4015"]]
    for cx, cy, bw, bh, dx, dy, sh, bd, pd, pat in standoff_specs:
        for sx, sy in standoff_offsets(dx, dy, pat):
            boss = Pos(cx + sx, cy + sy, z_seam + sh / 2.0) * Cylinder(bd / 2.0, sh)
            part = part + boss

    # Pilot screw holes
    for cx, cy, bw, bh, dx, dy, sh, bd, pd, pat in standoff_specs:
        for sx, sy in standoff_offsets(dx, dy, pat):
            hole = Pos(cx + sx, cy + sy, z_seam + sh / 2.0) * Cylinder(pd / 2.0, sh + 1.0)
            part = part - hole

    # 6× upward-facing magnet pockets (0.8 mm solid bottom floor in 3.0 mm lid)
    for mxy in p["MAG_LOWER_XY"]:
        part = part - make_vertical_mag_pocket(mxy, z_seam, face_up=True)

    # Bottom air intake grille right under A4988
    with BuildSketch(Plane.XY.offset(z_bot - 0.5)) as sk_inlet:
        for ix in (-53.5, -47.0, -40.5, -34.0, -27.5):
            with Locations((ix, -44.0)):
                SlotOverall(26.0, 2.8, rotation=90)
    part = part - extrude(sk_inlet.sketch, amount=p["LID_T"] + 1.0)

    # 4× recessed anti-slip rubber foot pockets on Z = -68.0
    for fx, fy in p["FOOT_XY"]:
        foot = Pos(fx, fy, z_bot + p["FOOT_DEPTH"] / 2.0 - 0.05) * Cylinder(
            p["FOOT_D"] / 2.0, p["FOOT_DEPTH"] + 0.1
        )
        part = part - foot

    part.label = "Bottom_Service_Lid"
    return part


# ==============================================================================
# 6. INTERNAL ELECTRONICS CLEARANCE MOCKUPS
# ==============================================================================
def build_electronics_mockups():
    p = PARAMS
    mockups = {}

    # 1. Haydon Kerk 43F4K body (42.3 x 42.3 x 34.0 mm) hanging below OEM steel lid Z=75
    mcx, mcy = p["MOTOR_CENTER"]
    m_body = Pos(mcx, mcy, 75.0 - 17.0) * Box(42.3, 42.3, 34.0)
    m_body.label = "Mockup_Motor_43F4K"
    mockups["motor_43f4k"] = m_body

    # 2. STL_3 + AS5600 clearance envelope centered inside 50.0 x 70.6 mm Part 1 cavity
    stl3_lower = Pos(mcx, mcy, 75.0 - 34.5) * Box(47.0, 56.5, 7.0)
    stl3_core_cut = Pos(mcx, mcy, 75.0 - 34.5) * Box(42.5, 42.5, 8.0)
    # Corner relief matching curved real STL_3 around P3(10.2, -67.8)
    p3_relief = Pos(10.20, -67.80, 75.0 - 34.5) * Cylinder(9.5, 9.0)
    stl3_upper = Pos(mcx + 9.0, mcy - 5.0, 75.0 - 52.0) * Box(24.0, 24.0, 18.0)
    enc = (stl3_lower - stl3_core_cut - p3_relief) + stl3_upper
    enc.label = "Mockup_STL3_Mount"
    mockups["stl3_mount"] = enc
    as5600_pins = Pos(mcx + 10.0, mcy - 7.4, 11.85) * Box(12.0, 4.0, 4.3)
    as5600_pins.label = "Mockup_AS5600_Pins"
    mockups["as5600_pins"] = as5600_pins

    # 3. PCB 4×6 cm + Arduino Nano V3 (real caliper: 17.7 mm from PCB bottom to Type-C, ~21.0 mm total!)
    cx, cy, bw, bh, _, _, sh, _, _, _ = p["PCB_NANO"]
    z_pcb = p["Z_SEAM_BOT"] + sh
    pcb = Pos(cx, cy, z_pcb + 1.6 / 2.0) * Box(bw, bh, 1.6)
    nano = Pos(cx + 8.0, cy, z_pcb + 17.7) * Box(43.2, 18.0, 6.0)
    pcb_assy = pcb + nano
    pcb_assy.label = "Mockup_PCB_4x6_Nano"
    mockups["pcb_nano"] = pcb_assy

    # 4. A4988 Stepper Shield (42 x 42 x 22 mm incl. driver & heatsink)
    cx, cy, bw, bh, _, _, sh, _, _, _ = p["A4988_SHD"]
    a49 = Pos(cx, cy, p["Z_SEAM_BOT"] + sh + 11.0) * Box(bw, bh, 22.0)
    a49.label = "Mockup_A4988_Shield"
    mockups["a4988"] = a49

    # 5. MOSFET SMC Module (34 x 17 x 14 mm)
    cx, cy, bw, bh, _, _, sh, _, _, _ = p["MOSFET"]
    mos = Pos(cx, cy, p["Z_SEAM_BOT"] + sh + 7.0) * Box(bw, bh, 14.0)
    mos.label = "Mockup_MOSFET_SMC"
    mockups["mosfet"] = mos

    # 6. XL4015 Buck Converter (23 x 54 x 13 mm rotated across Y)
    cx, cy, bw, bh, _, _, sh, _, _, _ = p["XL4015"]
    xl = Pos(cx, cy, p["Z_SEAM_BOT"] + sh + 6.5) * Box(bw, bh, 13.0)
    xl.label = "Mockup_XL4015"
    mockups["xl4015"] = xl

    # 7. OLED GM009605 PCB (caliper: 24.7 x 27.0 x 3.6 mm = 1.6 mm PCB + 2.0 mm solder joints)
    with BuildSketch(SLANT_PLANE.offset(p["OLED_PCB_FRONT_WALL"] + 0.05)) as sk_om:
        with Locations((0.0, p["HMI_ROW_TOP_U"])):
            Rectangle(24.7, 27.0)
    oled_m = extrude(sk_om.sketch, amount=3.6)
    oled_m.label = "Mockup_OLED_GM009605"
    mockups["oled"] = oled_m

    # 7b. 2× NXD-211 12V LEDs (Ø11.7 mm x 28 mm black body + Ø8.0 mm x 13 mm wire tail = 41 mm inward)
    for tag, v_led in [("L", -p["LED_OFFSET_V"]), ("R", +p["LED_OFFSET_V"])]:
        with BuildSketch(SLANT_PLANE.offset(p["LED_FRONT_LIP"] + 0.05)) as sk_lbdy:
            with Locations((v_led, p["HMI_LED_U"])):
                Circle_d(11.7)
        led_body = extrude(sk_lbdy.sketch, amount=28.0)
        with BuildSketch(SLANT_PLANE.offset(p["LED_FRONT_LIP"] + 28.05)) as sk_ltail:
            with Locations((v_led, p["HMI_LED_U"])):
                Circle_d(8.0)
        led_tail = extrude(sk_ltail.sketch, amount=13.0)
        led_assy = led_body + led_tail
        led_assy.label = f"Mockup_LED_NXD211_{tag}"
        mockups[f"led_{tag}"] = led_assy

    # 8. E-STOP Cherry MX Switch Body (13.8 x 13.8 x 8.5 mm)
    with BuildSketch(SLANT_PLANE.offset(p["ESTOP_WELL_RECESS"] + 0.05)) as sk_esm:
        with Locations((p["ESTOP_V"], p["HMI_ROW_BOT_U"])):
            Rectangle(13.8, 13.8)
    estop_m = extrude(sk_esm.sketch, amount=8.5)
    estop_m.label = "Mockup_ESTOP_MX"
    mockups["estop"] = estop_m

    # 9. EC11 Body (12.0 x 12.5 x 6.5 mm behind 45° inner wall)
    with BuildSketch(SLANT_PLANE.offset(p["WALL_T"] + 0.1)) as sk_ecm:
        with Locations((p["EC11_V"], p["HMI_ROW_BOT_U"])):
            Rectangle(12.0, 12.5)
    ec11_m = extrude(sk_ecm.sketch, amount=6.5)
    ec11_m.label = "Mockup_EC11_Body"
    mockups["ec11"] = ec11_m

    # 10. DC-005 Barrel Jack Body inside cradle
    dc_x_in = p["X_MAX"] - p["WALL_T"]
    dc_m = Pos(dc_x_in - 5.8, p["DC005_Y"], p["DC005_Z"]) * Box(11.5, 9.0, 11.0)
    dc_m.label = "Mockup_DC005"
    mockups["dc005"] = dc_m

    return mockups


# ==============================================================================
# 7. MAIN BUILD, INTERFERENCE CHECK & EXPORT
# ==============================================================================
def main():
    p1 = build_part1_upper()
    p2 = build_part2_lower()
    p3 = build_part3_lid()
    mockups = build_electronics_mockups()

    case_parts = [p1, p2, p3]
    report = {"parts": {}, "case_overlaps": [], "mockup_overlaps": [], "bed_check_a1_mini": {}}

    for part in case_parts:
        bb = part.bounding_box()
        sz = bb.size
        report["parts"][part.label] = {
            "volume_mm3": round(part.volume, 1),
            "bbox_min": [round(bb.min.X, 2), round(bb.min.Y, 2), round(bb.min.Z, 2)],
            "bbox_max": [round(bb.max.X, 2), round(bb.max.Y, 2), round(bb.max.Z, 2)],
            "size_mm": [round(sz.X, 2), round(sz.Y, 2), round(sz.Z, 2)],
            "is_valid": bool(part.is_valid),
        }
        fits = (sz.X <= 180.0 and sz.Y <= 180.0 and sz.Z <= 180.0)
        report["bed_check_a1_mini"][part.label] = {"fits_180mm": fits, "size_mm": [round(sz.X, 2), round(sz.Y, 2), round(sz.Z, 2)]}

    for i in range(len(case_parts)):
        for j in range(i + 1, len(case_parts)):
            inter = case_parts[i] & case_parts[j]
            vol = inter.volume if inter is not None else 0.0
            if vol > 0.01:
                report["case_overlaps"].append((case_parts[i].label, case_parts[j].label, round(vol, 3)))

    m_list = list(mockups.values())
    for m in m_list:
        for cp in case_parts:
            inter = m & cp
            vol = inter.volume if inter is not None else 0.0
            if vol > 0.01:
                report["mockup_overlaps"].append((m.label, cp.label, round(vol, 3)))
    for i in range(len(m_list)):
        for j in range(i + 1, len(m_list)):
            inter = m_list[i] & m_list[j]
            vol = inter.volume if inter is not None else 0.0
            if vol > 0.01:
                report["mockup_overlaps"].append((m_list[i].label, m_list[j].label, round(vol, 3)))

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    case_solids = []
    for cp in case_parts:
        s = cp.solids()[0]
        s.label = cp.label
        case_solids.append(s)
    mockup_solids = []
    for m in m_list:
        for s in m.solids():
            s.label = m.label
            mockup_solids.append(s)

    solid_assy = Compound(children=case_solids)
    solid_assy.label = "Case_Bom_Dinh_Luong_V2"
    check_assy = Compound(children=case_solids + mockup_solids)
    check_assy.label = "Case_Assembly_Check_V2"

    export_step(solid_assy, str(OUT_DIR / "Case_Bom_Dinh_Luong_Solid.step"))
    export_step(check_assy, str(OUT_DIR / "Case_Bom_Dinh_Luong_Assembly_Check.step"))

    # Print-oriented STLs for Bambu Lab A1 mini:
    # 1. Part 1 flipped 180° around X so flat open top rim (Z=75) rests on bed Z=0
    p1_print = Rot(180, 0, 0) * p1
    p1_print = Pos(0, 0, -p1_print.bounding_box().min.Z) * p1_print
    export_stl(p1_print, str(OUT_DIR / "STL_Case_1_Hop_Tren.stl"), tolerance=0.05, angular_tolerance=0.1)

    # 2. Part 2 flipped 180° around X so flat top plane (Z=0) rests on bed Z=0 (45° slant rises cleanly!)
    p2_print = Rot(180, 0, 0) * p2
    p2_print = Pos(0, 0, -p2_print.bounding_box().min.Z) * p2_print
    export_stl(p2_print, str(OUT_DIR / "STL_Case_2_Than_Duoi_Console.stl"), tolerance=0.05, angular_tolerance=0.1)

    # 3. Part 3 sits flat on Z=0 with standoffs & lip pointing upward
    p3_print = Pos(0, 0, -p3.bounding_box().min.Z) * p3
    export_stl(p3_print, str(OUT_DIR / "STL_Case_3_Nap_Day.stl"), tolerance=0.05, angular_tolerance=0.1)

    # Verify all 20 magnet pockets (Ø5.0 x 2.0 mm test magnet fits cleanly with 0.000 mm3 overlap!)
    mag_checks = []
    mag_spec = [
        ("P1_bottom", p1, PARAMS["MAG_UPPER_XY"], 0.0, False),
        ("P2_top",    p2, PARAMS["MAG_UPPER_XY"], 0.0, True),
        ("P2_bottom", p2, PARAMS["MAG_LOWER_XY"], PARAMS["Z_SEAM_BOT"], False),
        ("P3_top",    p3, PARAMS["MAG_LOWER_XY"], PARAMS["Z_SEAM_BOT"], True),
    ]
    for grp, host, xys, z_face, face_up in mag_spec:
        for idx, (mx, my) in enumerate(xys, 1):
            cz = (z_face + 1.0) if not face_up else (z_face - 1.0)
            test_mag = Pos(mx, my, cz) * Cylinder(2.5, 2.0)  # real Ø5 x 2 mm magnet
            inter = host & test_mag
            ov = inter.volume if inter is not None else 0.0
            # Also check there is surrounding solid material (not floating in air!)
            ring = Pos(mx, my, cz) * (Cylinder(3.6, 1.8) - Cylinder(2.65, 2.2))
            ring_inter = host & ring
            ring_vol = ring_inter.volume if ring_inter is not None else 0.0
            mag_checks.append({
                "pocket": f"{grp}_{idx}",
                "xy": [mx, my],
                "magnet_overlap_mm3": round(ov, 4),
                "wall_ring_vol_mm3": round(ring_vol, 1),
                "ok": (ov < 0.001 and ring_vol > 15.0),
            })
    report["magnet_pocket_check"] = {
        "total": len(mag_checks),
        "passed": sum(1 for c in mag_checks if c["ok"]),
        "failed": [c for c in mag_checks if not c["ok"]],
    }

    print("=== V2.0 BUILD & INTERFERENCE AUDIT REPORT ===")
    print(json.dumps(report, indent=2))
    print(f"Compound solid count: {len(solid_assy.solids())}")
    for idx, s in enumerate(solid_assy.solids()):
        print(f"  Solid {idx}: label={getattr(s, 'label', '')}, vol={s.volume:.1f}")
    return solid_assy


result = main()
