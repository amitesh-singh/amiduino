# Series–Series Feedback Triple (Transconductance Amplifier)

Source: Sedra & Smith, *Microelectronic Circuits* 7th ed., §11.5 (Fig. 11.21), p. 851.

![Feedback triple circuit](images/feedback-triple-circuit.png)

## Problem

The feedback network samples the emitter current I_o of Q3, so I_o is the output quantity. In practice the
collector current I_c = αI_o is used as the output, and R_out is the resistance seen at Q3's collector.
I_c can be passed through R_C3 to give an output voltage V_o.

Given:

- I_C1 = 0.6 mA, I_C2 = 1 mA, I_C3 = 4 mA
- h_fe = 100 for all three transistors, r_o = ∞
- R_C1 = 9 kΩ, R_C2 = 5 kΩ, R_C3 = 600 Ω
- R_E1 = 100 Ω, R_F = 640 Ω, R_E2 = 100 Ω

Find: β, A, A_f = I_o/V_s, R_in, R_of, R_out and V_o/V_s.

---

## 1. How the feedback works

**Forward path (three gain stages):**

- **Q1** is a common-emitter stage. It amplifies V_be1 = V_s − V_e1 and **inverts**.
- **Q2** is a common-emitter stage driven from Q1's collector. It **inverts** again.
- **Q3** converts its base voltage into the emitter current I_o and does **not invert**.

Two inversions mean I_o rises when V_s rises.

**Feedback network (R_E1, R_F, R_E2):**

- **Sampling (output side):** I_o flows into the network in series with the output loop, so the network
  senses output **current**. This is series sampling.
- **Mixing (input side):** Part of I_o flows through R_F into R_E1 and creates V_f at Q1's emitter.
  V_f is in series with V_s in the base–emitter loop, so V_be1 = V_s − V_f. This is series mixing.

**Why it is negative feedback:**

1. V_s goes up, so Q1's collector goes down.
2. Q2's collector goes up.
3. Q3's base goes up, so I_o goes up.
4. More current flows through R_F into R_E1, so V_f goes up.
5. V_be1 = V_s − V_f goes down, which opposes the original increase.

**What this feedback type implies:** series–series feedback stabilises a transconductance,
A_f = I_o/V_s ≈ 1/β. It **raises** both the input and the output resistance by (1 + Aβ).

---

## 2. Feedback factor β

![Feedback network for β](images/feedback-network-beta.png)

### Definition

The network converts the output current into a voltage at the input:

$$
\beta = \frac{V_f}{I_o}\quad[\Omega]
$$

β is found with the **input port open** (I₁ = 0), because Q1's emitter current through R_E1 is a
loading effect and is already counted in the A circuit. In two-port terms, β = z₁₂.

### Method A: Current divider

I_o reaches the top of R_E2 and has two paths to ground: R_E2 (100 Ω), or R_F + R_E1 (740 Ω).

$$
I_F = I_o\frac{R_{E2}}{R_{E2}+R_F+R_{E1}} = I_o\frac{100}{840} = 0.119\,I_o
$$

$$
V_f = I_F R_{E1} = 11.9\,I_o
$$

$$
\boxed{\beta = \frac{R_{E1}R_{E2}}{R_{E1}+R_F+R_{E2}} = \frac{100\cdot 100}{840} = 11.9\ \Omega}
$$

### Method B: Thevenin source transformation

I_o in parallel with R_E2 is a Norton source. Convert it to Thevenin form:

$$
V_{th} = I_o R_{E2} = 100\,I_o,\qquad R_{th} = R_{E2} = 100\ \Omega
$$

The circuit becomes a single series loop:

```
  V_f ●───────R_F (640)────R_E2 (100)────(+ 100·I_o −)───┐
      │                                                  │
    R_E1 (100)                                           │
      │                                                  │
  GND ┴──────────────────────────────────────────────────┘
```

Apply the voltage divider:

$$
V_f = I_o R_{E2}\cdot\frac{R_{E1}}{R_{E1}+R_F+R_{E2}} = 11.9\,I_o
$$

This is the same result. A current divider in the Norton picture becomes a voltage divider in the
Thevenin picture.

### Limiting-case checks

- **R_F → 0:** β = R_E1 ‖ R_E2 = 50 Ω. This is the maximum feedback.
- **R_F → ∞:** β → 0. There is no feedback.
- **Larger R_F** gives a smaller β, which gives a larger closed-loop gain 1/β. R_F is the
  gain-setting resistor.

### Thevenin equivalent seen by Q1's emitter (z-parameter view)

- **V_th** (port open) = β·I_o. This is why β is defined with the input port open.
- **R_th** (I_o source opened) = R_E1 ‖ (R_F + R_E2) = 100 ‖ 740 = **88.1 Ω = R₁₁**.

```
   Q1 emitter ●────R₁₁ = 88.1 Ω────(+ β·I_o −)────┐
                                                  │
                                                 GND
```

$$
V_{e1} = \underbrace{R_{11}\,i_{e1}}_{\text{loading → A circuit}} + \underbrace{\beta\,I_o}_{\text{feedback}}
$$

On the output side, the same method gives R₂₂ = R_E2 ‖ (R_F + R_E1) = 88.1 Ω.

Full two-port model:

$$
\begin{aligned}
V_1 &= z_{11}I_1 + z_{12}I_2 = R_{11}\,i_{e1} + \beta\,I_o\\
V_2 &= z_{21}I_1 + z_{22}I_2 \approx R_{22}\,I_o \quad(\text{forward term } z_{21} \text{ neglected})
\end{aligned}
$$

Series-connected ports have voltages that add, so z-parameters (Thevenin) fit. Shunt-connected ports use
y-parameters (Norton) instead.

---

## 3. A circuit (with loading)

- R₁₁ = 88.1 Ω goes in Q1's emitter.
- R₂₂ = 88.1 Ω goes in Q3's emitter.

Small-signal parameters (V_T = 25 mV):

| Transistor | I_C    | Parameters                        |
|------------|--------|-----------------------------------|
| Q1         | 0.6 mA | r_e1 = 41.7 Ω                     |
| Q2         | 1 mA   | g_m2 = 40 mA/V, r_π2 = 2.5 kΩ     |
| Q3         | 4 mA   | r_e3 = 6.25 Ω, r_π3 = 625 Ω       |

## 4. Open-loop gain A = I_o / V_i

**Stage 1 (Q1):**

- i_c1 = α V_i / (r_e1 + R₁₁) = 0.99 V_i / 129.8
- Collector load: R_C1 ‖ r_π2 = 9k ‖ 2.5k = 1.957 kΩ
- v_c1/V_i = **−14.93 V/V**

**Stage 2 (Q2):**

- R_in3 = (h_fe+1)(r_e3 + R₂₂) = 101 × 94.35 = 9.53 kΩ
- Collector load: R_C2 ‖ R_in3 = 5k ‖ 9.53k = 3.28 kΩ
- v_b3/v_c1 = −g_m2 × 3.28k = **−131.2 V/V**

**Stage 3 (Q3):**

- I_o / v_b3 = 1/(r_e3 + R₂₂) = 1/94.35 = **10.6 mA/V**

**Overall:**

$$
A = 14.93 \times 131.2 \times 0.0106 \approx \mathbf{20.7\ A/V}
$$

## 5. Closed-loop transconductance

$$
A\beta = 20.7 \times 11.9 = 246.3,\qquad 1+A\beta = 247.3
$$

$$
A_f = \frac{A}{1+A\beta} = \frac{20.7}{247.3} = \mathbf{83.7\ mA/V}\quad(\text{ideal } 1/\beta = 84\ \text{mA/V})
$$

## 6. Input resistance

- A circuit: R_i = (h_fe+1)(r_e1 + R₁₁) = 101 × 129.8 = 13.1 kΩ
- With feedback: R_if = R_i(1 + Aβ) = 13.1k × 247.3 ≈ **3.24 MΩ**
- R_s = 0, so R_in = R_if ≈ 3.24 MΩ

## 7. Output resistance

**R_of, seen at the Y–Y′ break:**

$$
R_o = R_{22} + \frac{R_{C2}+r_{\pi3}}{h_{fe}+1} = 88.1 + \frac{5625}{101} = 143.8\ \Omega
$$

$$
R_{of} = R_o(1+A\beta) = 143.8 \times 247.3 \approx \mathbf{35.6\ k\Omega}
$$

**R_out, seen at Q3's collector:** R_out = ∞ because r_o = ∞. With a finite r_o, R_out is very large and
limited to roughly β·r_o3.

## 8. Voltage gain V_o / V_s

$$
\frac{V_o}{V_s} = -\alpha A_f R_{C3} = -0.99 \times 83.7\text{m} \times 600 \approx \mathbf{-49.7\ V/V}
$$

The ideal value is −R_C3/β = −50.4 V/V. The gain is set by resistor ratios, not by transistor parameters.

---

## Summary

| Quantity  | Value                 |
|-----------|-----------------------|
| β         | 11.9 Ω                |
| R₁₁ = R₂₂ | 88.1 Ω                |
| A         | 20.7 A/V              |
| 1 + Aβ    | 247.3                 |
| A_f       | 83.7 mA/V (ideal 84)  |
| R_in      | ≈ 3.24 MΩ             |
| R_of      | ≈ 35.6 kΩ             |
| R_out     | ∞ (r_o = ∞)           |
| V_o/V_s   | ≈ −49.7 V/V           |
