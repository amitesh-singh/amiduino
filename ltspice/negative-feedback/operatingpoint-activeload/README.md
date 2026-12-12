# Active (Feedback) Biasing of a BJT Amplifier

![Schematic](schematic.png)

This circuit sets the DC operating point (the quiescent collector current) of an NPN amplifier transistor, **Q10**, using a second, PNP transistor, **Q12**, as an *error amplifier* in a DC negative-feedback loop. Compared with a single base resistor or a plain resistor divider, the bias current depends on **resistor ratios and a reference**. It depends very little on the transistor's β, on its V<sub>BE</sub>, or on temperature.

> **Assumption about the wiring.** In the schematic, the wire from Q12's collector runs left across R24 and ends at the top of R21. I treat it as connected to R21 only, **not** to R24. In LTspice a wire that crosses a part without ending on a pin makes no connection. If your `.asc` actually joins that wire to R24, the analysis below changes, so check this first.

---

## 1. Components and roles

| Ref | Value | Role |
|---|---|---|
| Q10 | BC847A (NPN) | Amplifier transistor. Its I<sub>C</sub> is the operating point we want to fix. |
| R23 | 20 Ω | **Sense resistor** in the supply path. The voltage across it measures the current. |
| R24 | 80 Ω | Collector resistor of Q10 (the DC load / signal-gain resistor). |
| D3 | 1N4148 | Reference diode. Its forward drop cancels Q12's V<sub>EB</sub> (temperature compensation). |
| R27 | 2.05 kΩ | Upper leg of the reference divider. Its drop is the **reference voltage**. |
| R28 | 16 kΩ | Lower leg of the reference divider. Sets the reference current. |
| Q12 | BC557B (PNP) | **Error amplifier**. Compares the drop across R23 with the reference drop across R27. |
| R21 | 1.3 kΩ | Upper leg of the base divider for Q10, fed by Q12's collector. |
| R22 | 2 kΩ | Lower leg of the base divider. Together with R21 it sets Q12's collector voltage. |

---

## 2. Block view

```
VCC ──┬───────────────┐
      │               │
     R23 (sense)     D3 ── R27 ──┬── Q12 base
      │                          │
      ├── Q12 emitter           R28
      │                          │
     R24                        GND
      │
   Q10 collector

Q12 collector ─► R21 ─┬─► Q10 base
                      │
                     R22
                      │
                     GND
```

- **Reference path:** VCC → D3 → R27 → R28 → GND. It produces a stable reference at Q12's base.
- **Sense path:** VCC → R23 → R24 → Q10 → GND. The current flowing here is Q10's collector current.
- **Error amplifier:** Q12 compares the two and drives Q10's base through R21/R22.

---

## 3. Analysis

### 3.1 The reference divider

Neglecting Q12's base current (it is small, as shown later), the divider current is

$$I_{div} = \frac{V_{CC} - V_{D3}}{R_{27} + R_{28}}, \qquad V_{D3}\approx 0.65\ \text{V}$$

With R27 + R28 = 2.05 kΩ + 16 kΩ = 18.05 kΩ:

$$I_{div} = \frac{V_{CC} - 0.65}{18.05\text{k}}$$

Q12's base voltage, referred to V<sub>CC</sub>:

$$V_{CC} - V_{B12} = V_{D3} + I_{div}R_{27}$$

### 3.2 The sense side

Q12's emitter connects to the node between R23 and R24. The current through R23 is I<sub>23</sub>, so

$$V_{CC} - V_{E12} = I_{23}R_{23}$$

where

$$I_{23} = I_{C10} + I_{E12}$$

(Q10's collector current plus the small current Q12 sends into the R21/R22 divider).

### 3.3 The balance condition

Q12's emitter–base voltage is the difference between its emitter and base potentials:

$$V_{EB12} = V_{E12} - V_{B12} = \underbrace{(V_{D3} + I_{div}R_{27})}_{V_{CC}-V_{B12}} - \underbrace{I_{23}R_{23}}_{V_{CC}-V_{E12}}$$

Rearranging gives the central result:

$$\boxed{I_{23}R_{23} = I_{div}R_{27} + \bigl(V_{D3} - V_{EB12}\bigr)}$$

D3 and Q12's base–emitter junction both sit at about 0.6–0.7 V and both have a temperature coefficient of about −2 mV/°C. So **V<sub>D3</sub> − V<sub>EB12</sub> ≈ 0** and the bracket nearly vanishes:

$$I_{23} \approx I_{div}\,\frac{R_{27}}{R_{23}} = \frac{V_{CC}-V_{D3}}{R_{27}+R_{28}}\cdot\frac{R_{27}}{R_{23}}$$

Since I<sub>E12</sub> is much smaller than I<sub>C10</sub> (see §3.5), I<sub>C10</sub> ≈ I<sub>23</sub>. With the values in the schematic, R27/R23 = 2050/20 ≈ **102.5**, so

$$I_{C10} \approx 102.5\; I_{div}$$

> **Reading.** The collector current is set by a *ratio of two resistors* (R27/R23) multiplied by the divider current. No transistor parameter appears in the first-order result.

### 3.4 How the feedback loop corrects errors

Suppose I<sub>C10</sub> rises for any reason (higher β, higher temperature, and so on):

1. The drop I<sub>23</sub>R<sub>23</sub> increases, so Q12's emitter voltage falls.
2. V<sub>EB12</sub> decreases (the base reference is fixed), so Q12 conducts **less**.
3. Less current flows into R21/R22, so Q10's base voltage falls.
4. I<sub>C10</sub> falls back. ✔

A fall in I<sub>C10</sub> triggers the same chain in reverse. This is **negative feedback at DC**.

Because Q12 has gain (exponential I–V), a very small change in V<sub>EB12</sub> produces a large change in the base drive. The loop therefore holds I<sub>23</sub>R<sub>23</sub> very close to the reference value I<sub>div</sub>R<sub>27</sub>.

### 3.5 Q10's base and Q12's collector

Q10 is in its active region, so V<sub>BE10</sub> ≈ 0.65 V. R21 and R22 form a divider whose tap is Q10's base, and the loop's other end is Q12's collector:

$$V_{C12} = V_{BE10}\,\frac{R_{21}+R_{22}}{R_{22}} = 0.65\cdot\frac{1.3\text{k}+2\text{k}}{2\text{k}} \approx 1.07\ \text{V}$$

The current flowing down the divider is

$$I_{div2} = \frac{V_{C12}}{R_{21}+R_{22}} = \frac{1.07}{3.3\text{k}} \approx 0.325\ \text{mA}$$

Q12's collector current must also supply Q10's base current:

$$I_{C12} \approx I_{div2} + I_{B10} = 0.325\ \text{mA} + \frac{I_{C10}}{\beta_{10}}$$

Q12's collector sits at about 1.07 V, far below its emitter, so its V<sub>EC</sub> is well above the 0.2 V needed to stay out of saturation. Q12 is therefore in its active region, which the analysis assumes.

---

## 4. Numerical examples

### Example A: V<sub>CC</sub> = 5 V

| Quantity | Calculation | Result |
|---|---|---|
| I<sub>div</sub> | (5 − 0.65) / 18.05 kΩ | 0.241 mA |
| Reference drop I<sub>div</sub>R<sub>27</sub> | 0.241 mA × 2.05 kΩ | 0.494 V |
| I<sub>C10</sub> ≈ I<sub>23</sub> | 0.494 V / 20 Ω | **≈ 24.7 mA** |
| Drop in R23 + R24 | 24.7 mA × 100 Ω | 2.47 V |
| V<sub>C10</sub> | 5 − 2.47 | ≈ 2.53 V |
| P<sub>Q10</sub> | 2.53 V × 24.7 mA | ≈ 62 mW (fine for a BC847) |
| Q12 emitter voltage | 5 − 0.494 | ≈ 4.5 V, so V<sub>EC12</sub> ≈ 3.4 V (active) |

### Example B: V<sub>CC</sub> = 12 V

| Quantity | Result |
|---|---|
| I<sub>div</sub> | 0.629 mA |
| I<sub>C10</sub> | 0.629 mA × 102.5 ≈ **64.5 mA** |
| V<sub>C10</sub> | 12 − 6.45 ≈ 5.55 V |
| P<sub>Q10</sub> | ≈ 358 mW, **over the 250 mW rating of the BC847** |

To keep a 12 V design inside the rating, raise R23 or lower R27. For example, R23 = 100 Ω gives about 13 mA.

---

## 5. Sensitivity to β

Let β of Q10 change from 110 to 800 (the whole BC847A–C spread), at V<sub>CC</sub> = 5 V, I<sub>C10</sub> ≈ 24.7 mA:

| β<sub>10</sub> | I<sub>B10</sub> | I<sub>C12</sub> ≈ 0.325 mA + I<sub>B10</sub> |
|---|---|---|
| 110 | 0.225 mA | 0.55 mA |
| 800 | 0.031 mA | 0.356 mA |

Q12's V<sub>EB</sub> shifts because its collector current changes:

$$\Delta V_{EB12} = V_T \ln\frac{0.55}{0.356} \approx 26\text{ mV}\times 0.435 \approx 11\ \text{mV}$$

The resulting shift in the collector current is

$$\Delta I_{C10} \approx \frac{\Delta V_{EB12}}{R_{23}} = \frac{11\text{ mV}}{20\ \Omega} \approx 0.57\ \text{mA} \;\approx\; 2.3\%$$

So a **7× change in β moves the operating point by only about 2%**. A simple base-resistor bias would change by roughly 7×.

The same logic explains the error from an imperfect V<sub>D3</sub> − V<sub>EB12</sub> cancellation. A residual of 50 mV (the junctions run at different currents) moves I<sub>23</sub> by 50 mV / 20 Ω = 2.5 mA, about 10%. That is why D3 is included. Without it the error would be about 650 mV / 20 Ω ≈ 32 mA.

---

## 6. Design equations

To choose components for a target I<sub>C</sub>:

$$I_C \approx \frac{V_{CC}-V_{D3}}{R_{27}+R_{28}}\cdot\frac{R_{27}}{R_{23}}$$

1. Choose I<sub>C</sub> and the allowed drop V<sub>R23</sub> = I<sub>C</sub>R<sub>23</sub> (typically 0.2–1 V).
2. Choose the divider current I<sub>div</sub> ≫ I<sub>B12</sub> (a few hundred µA).
3. R<sub>27</sub> = V<sub>R23</sub> / I<sub>div</sub>.
4. R<sub>28</sub> = (V<sub>CC</sub> − V<sub>D3</sub>) / I<sub>div</sub> − R<sub>27</sub>.
5. Choose R<sub>24</sub> for the required collector swing and gain, and check V<sub>C10</sub> = V<sub>CC</sub> − I<sub>C</sub>(R<sub>23</sub>+R<sub>24</sub>) leaves enough V<sub>CE</sub>.
6. Choose R21 and R22 so the tap gives V<sub>BE10</sub> at Q12's chosen collector voltage: V<sub>C12</sub> = V<sub>BE10</sub>(1 + R21/R22). Keep the divider current well above I<sub>B10</sub>.

---

## 7. Practical caveats

- **Signal gain.** The feedback loop also acts on AC signals, so it will fight the gain unless it is decoupled. Put a capacitor across R22 or bypass the base divider, and AC-couple the input into Q10's base.
- **Stability.** The loop has high DC gain and can oscillate. A small capacitor (tens of pF to a few nF) from Q10's base to ground, or from Q12's collector to its emitter, usually fixes it.
- **Dissipation.** Check the power in Q10 and R23 at your V<sub>CC</sub> (see Example B).
- **Headroom.** V<sub>E12</sub> = V<sub>CC</sub> − I<sub>23</sub>R<sub>23</sub> must stay well above V<sub>C12</sub> ≈ 1.07 V so Q12 is not saturated. This limits how small V<sub>CC</sub> can be.
- **Tolerance.** I<sub>C</sub> depends on the ratio R27/R23, so use 1% resistors, with R23 matched most carefully (it is small, and its absolute value matters).
- **Simulation.** Run `.op` in LTspice and compare I(R23) with the formula above. The residual V<sub>D3</sub> − V<sub>EB12</sub> is the main source of difference.
