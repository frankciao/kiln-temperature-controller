# DIY Kiln / Muffle-Furnace Temperature Controller

A small **educational** PID temperature controller for electric kilns, muffle
furnaces and heat-treatment setups. Built around an Arduino, a K-type
thermocouple via a MAX6675 module, and a solid-state relay (SSR) driving the
heater.

> This is a personal DIY / learning project. It is **not** a commercial
> product and **not** a replacement for a certified industrial controller or
> a proper safety system.

## What it does

- Reads a K-type thermocouple through a MAX6675 module.
- Runs a PID loop and drives an SSR with time-proportional output.
- Software over-temperature cut-off and thermocouple-fault shutdown.
- Prints temperature / setpoint / output / SSR state to the Serial Monitor.

## Hardware

- Arduino Uno / Nano (5 V logic)
- MAX6675 K-type thermocouple module + K-type thermocouple
- SSR rated for your heater voltage/current (for example a 25 A / 240 V SSR
  for a small kiln; size it with margin)
- Heater element / kiln (mains powered)
- Optional but recommended: 16x2 LCD, independent hardware over-temperature
  cut-out, thermal fuse, mechanical contactor

## Wiring (logic side)

| MAX6675 pin | Arduino pin |
|-------------|-------------|
| SCK         | D11         |
| CS          | D10         |
| SO (MISO)   | D12         |
| VCC         | 5 V         |
| GND         | GND         |

| SSR control | Arduino pin |
|-------------|-------------|
| + (input)   | D9          |
| - (input)   | GND         |

The mains side (heater <-> SSR <-> mains supply) must be wired by a qualified
electrician with the power disconnected.

## Libraries (Arduino Library Manager)

- **PID** by Brett Beauregard
- **Adafruit MAX6675** (or the library matching your MAX6675 module)

## Safety — read before powering up

- Mains voltage is lethal. Have a qualified electrician wire the heater and SSR.
- Use an **independent hardware** over-temperature protector / thermal fuse in
  series with the heater. The software limit in the sketch is a last resort,
  not a substitute.
- SSRs can fail shorted (heater stuck ON). A mechanical contactor or thermal
  fuse is advised for anything that runs unattended.
- The thermocouple must be electrically insulated from the element/furnace and
  placed at the point that best represents the furnace temperature.
- Run the first heat-up attended, ideally with a separate reference thermometer.
- Keep the setpoint below the rated temperature of the heating elements,
  insulation and crucibles.

## Tuning the PID

The `Kp / Ki / Kd` values in the sketch are **starting points only**. Thermal
mass, heater power, thermocouple placement and insulation differ from kiln to
kiln, so the loop must be tuned for your own furnace.

A simple manual approach:

1. Set `Ki = 0`, `Kd = 0` and raise `Kp` until the temperature approaches the
   setpoint with a small, acceptable overshoot/oscillation.
2. Add a small `Ki` to remove steady-state error.
3. Add a little `Kd` to damp overshoot.
4. Re-check over several heat-up/cool-down cycles.

## Temperature range notes

- The MAX6675 module has a practical range of roughly **0–1024 °C** and about
  0.25 °C resolution; it is fine for low-to-mid temperature kilns.
- A standard K-type thermocouple is intended for lower temperatures. For very
  high-temperature furnaces (for example around 1600 °C MoSi₂ element furnaces),
  use a suitable thermocouple type (such as Type B/R/S) and a matching
  controller, not a MAX6675/K-type setup.

## Author

Frank — working with MoSi₂/SiC heating elements, muffle/vacuum furnaces and
alumina crucibles. More notes and equipment: <https://www.heatingdriver.com/>
