# Active Biasing Techniques for BJT Amplifiers

A study report: theory, proofs, worked examples and practice problems.

**Companion file:** [README.md](README.md) analyses the specific circuit in [schematic.png](schematic.png) (the Q10/Q12 sense-resistor feedback bias). This report covers that circuit's family and its alternatives.

**Conventions used throughout**

| Symbol | Value / meaning |
|---|---|
| $V_T = kT/q$ | 25.85 mV at 300 K (26 mV is used when rounding) |
| $V_{BE}$ | 0.65 V for small-signal silicon BJTs at about 1 mA, unless stated |
| $\dfrac{dV_{BE}}{dT}$ | about −2 mV/K at constant current |
| $\alpha = \beta/(\beta+1)$ | Common-base current gain, treated as 1 when stated |
| $V_A$ | Early voltage, with $r_o = V_A/I_C$ |
| $g_m = I_C/V_T$ | Transconductance |

Basic device equation (forward active region):

$$I_C = I_S\,e^{V_{BE}/V_T}\left(1+\frac{V_{CE}}{V_A}\right), \qquad I_B = \frac{I_C}{\beta}$$

---

## Contents

0. [Why bias actively? Baseline numbers](#0-why-bias-actively-baseline-numbers)
1. [Current-mirror bias](#1-current-mirror-bias)
2. [V<sub>BE</sub>-referenced current source (your circuit's family)](#2-vbe-referenced-current-source-sense-resistor-feedback)
3. [PTAT / bandgap bias](#3-ptat--bandgap-bias)
4. [Op-amp DC servo](#4-op-amp-dc-servo)
5. [Tail current source (differential pair)](#5-tail-current-source-differential-pair)
6. [V<sub>BE</sub> multiplier](#6-vbe-multiplier-rubber-diode)
7. [Active (current-source) load](#7-active-current-source-load)
8. [Bootstrapped bias](#8-bootstrapped-bias)
9. [Comparison and selection guide](#9-comparison-and-selection-guide)
10. [Verifying in LTspice](#10-verifying-in-ltspice)

Every section ends with practice problems. The answers are collapsed under each one. Try the problem first, then expand it.

---

## 0. Why bias actively? Baseline numbers

A bias network has to hold $I_C$ steady against three things: transistor-to-transistor β spread, temperature, and supply variation. The sensitivity of the quiescent current to a parameter $x$ is

$$S_x = \frac{x}{I_C}\frac{\partial I_C}{\partial x}$$

### 0.1 Fixed-base-resistor bias

$$I_C = \beta\,\frac{V_{CC}-V_{BE}}{R_B} \;\Rightarrow\; S_\beta = 1$$

$I_C$ is directly proportional to β. A BC847A–C spread of 110–800 gives a **7×** change in current, so this is unusable for a controlled Q-point.

### 0.2 Emitter-degenerated divider (the passive benchmark)

Thevenin-reduce the divider: $V_{TH}=V_{CC}\frac{R_2}{R_1+R_2}$, $R_{TH}=R_1\parallel R_2$. KVL around the base loop gives

$$V_{TH} = I_B R_{TH} + V_{BE} + (\beta+1)I_B R_E
\;\Rightarrow\;
I_C \approx \frac{V_{TH}-V_{BE}}{R_E + R_{TH}/(\beta+1)}$$

$$S_\beta = \frac{R_{TH}/(\beta+1)}{R_E + R_{TH}/(\beta+1)}$$

**Worked baseline** ($V_{CC}=12$ V, $R_1=47$ k, $R_2=10$ k, $R_E=1$ k):

$V_{TH}=2.105$ V, $R_{TH}=8.246$ kΩ.

| β | $R_{TH}/(\beta+1)$ | $I_C$ |
|---|---|---|
| 100 | 81.6 Ω | $1.455/1081.6 = 1.346$ mA |
| 300 | 27.4 Ω | $1.455/1027.4 = 1.416$ mA |

A 3× β change gives a **5.3%** change in $I_C$. For temperature, $\Delta I_C \approx \Delta V_{BE}/R_E = 2\ \mu\text{A/K}$, about −0.15%/K.

This is decent, but its stability comes from $R_E$ dropping about 1.4 V, and that headroom is often unaffordable. The active methods below get comparable or better stability with much less voltage dropped, or add useful properties such as constant $g_m$, high output resistance, or exact DC output level.

---

## 1. Current-mirror bias

### 1.1 Circuit

```
        VCC                 VCC
         │                   │
         R               (load / amplifier)
         │                   │
   Iref ─┤                   ├─ Iout = I_C2
         │                   │
   ┌─────┴──┐             Q2 (collector)
   │  Q1    ├──────┬──── base
   │ (diode-│      │
   │  conn.)│      │
   └────┬───┘      Q2
        │           │
       GND         GND
```

Q1 is diode-connected (collector tied to base), so $V_{CB1}=0$ and Q1 is in the active region. Q1 and Q2 share the same $V_{BE}$.

### 1.2 Proof: basic mirror

Ignoring Early effect, $I_{C1}=I_{S1}e^{V_{BE}/V_T}$ and $I_{C2}=I_{S2}e^{V_{BE}/V_T}$. Their ratio depends only on the saturation currents. Define the area ratio $m = I_{S2}/I_{S1}$:

$$I_{C2} = m\,I_{C1}$$

KCL at Q1's collector node (the base currents of both transistors come out of $I_{ref}$):

$$I_{ref} = I_{C1} + I_{B1} + I_{B2} = I_{C1} + \frac{I_{C1}}{\beta} + \frac{I_{C2}}{\beta} = I_{C1}\left(1+\frac{1+m}{\beta}\right)$$

So

$$\boxed{I_{out}=I_{C2}= \frac{m\,I_{ref}}{1+\dfrac{1+m}{\beta}}}, \qquad I_{ref}=\frac{V_{CC}-V_{BE}}{R}$$

For $m=1$: $I_{out}=I_{ref}/(1+2/\beta)$. $\blacksquare$

**Early-effect error.** Q1 has $V_{CE1}=V_{BE}\approx0.7$ V, while Q2 sits at $V_{CE2}=V_{out}$. Including the Early term, the systematic mismatch is $(1+V_{CE2}/V_A)/(1+V_{BE}/V_A)$. The small-signal output resistance is $r_{out}=r_{o2}=V_A/I_{out}$.

### 1.3 Proof: Wilson mirror (β-error becomes about 2/β²)

Circuit: Q1 and Q2 are a matched pair sharing a base node B, with emitters at ground. Q2 is diode-connected (its collector is tied to B). $I_{ref}$ enters node X, which is Q1's collector and also Q3's base. Q3's emitter goes to node B and its collector is the output.

- Q1 and Q2 see the same $V_{BE}$ (same base node, same emitter), so $I_{C1}=I_{C2}=I$.
- Node B (current into B equals current out of B):

$$I_{E3} = I_{C2}+I_{B1}+I_{B2} = I\left(1+\frac{2}{\beta}\right)$$

- Q3's emitter current is $I_{E3}=I_{out}\dfrac{\beta+1}{\beta}$. Therefore

$$I = I_{out}\,\frac{\beta+1}{\beta}\cdot\frac{\beta}{\beta+2}=I_{out}\,\frac{\beta+1}{\beta+2}$$

- Node X:

$$I_{ref}=I_{C1}+I_{B3}=I_{out}\left[\frac{\beta+1}{\beta+2}+\frac1\beta\right]
= I_{out}\,\frac{\beta(\beta+1)+(\beta+2)}{\beta(\beta+2)}
= I_{out}\,\frac{\beta^2+2\beta+2}{\beta^2+2\beta}$$

$$\boxed{\frac{I_{out}}{I_{ref}}=\frac{\beta^2+2\beta}{\beta^2+2\beta+2}\approx 1-\frac{2}{\beta^2}}\qquad\blacksquare$$

It also raises $r_{out}$ to about $\beta r_o/2$.

### 1.4 Proof: Widlar mirror (µA currents from a modest resistor)

Add $R_E$ in Q2's emitter. With $\alpha\approx1$:

$$V_{BE1}=V_T\ln\frac{I_{ref}}{I_S},\qquad V_{BE2}=V_T\ln\frac{I_{out}}{I_S}$$

KVL around the two base-emitter junctions and $R_E$: $V_{BE1}=V_{BE2}+I_{out}R_E$. Subtract the two expressions:

$$\boxed{I_{out}R_E = V_T\ln\frac{I_{ref}}{I_{out}}}\qquad\blacksquare$$

The equation is transcendental in $I_{out}$. It is easy to solve for $R_E$ given both currents, which is the normal design direction.

### 1.5 Worked examples

**Example 1.1: Basic mirror.** $V_{CC}=10$ V, $R=9.3$ kΩ, $V_{BE}=0.7$ V, β = 100, $m=1$.

$I_{ref}=9.3/9.3\text{k}=1.000$ mA. $I_{out}=1/(1+0.02)=0.980$ mA, an error of **−1.96%**. At β = 50 the error is $-3.85\%$.

**Example 1.2: Early error.** Same circuit with $V_A=100$ V and $V_{out}=5$ V. The ratio is $(1+0.05)/(1+0.007)=1.043$, so the output is about **4.3% high**. Add the β error and $I_{out}\approx1.022$ mA. Early error is usually the larger of the two.

**Example 1.3: Widlar.** $I_{ref}=1$ mA, $I_{out}=10$ µA.

$R_E=V_T\ln(100)/I_{out}=0.02585\times4.605/10\ \mu\text{A}=\mathbf{11.9\ k\Omega}$ (a plain mirror would have to reduce its current with a much larger resistor, in the megohm range, and would be a poor circuit for the same job).

### 1.6 Practice problems

**P1.1** Basic mirror: $V_{CC}=12$ V, $R=5.6$ kΩ, $V_{BE}=0.7$ V, β = 100. Find $I_{ref}$ and $I_{out}$.

**P1.2** A mirror with area ratio $m=4$, β = 100, must deliver $I_{out}=2$ mA. What $I_{ref}$ is needed, and how far is that from the naive $I_{out}/4$?

**P1.3** Compare the output error of a basic mirror and a Wilson mirror at β = 50.

**P1.4** Widlar: $I_{ref}=0.5$ mA and $I_{out}=20\ \mu$A. Find $R_E$.

<details><summary>Answers</summary>

**P1.1** $I_{ref}=11.3/5.6\text{k}=2.018$ mA. $I_{out}=2.018/1.02=\mathbf{1.978}$ mA.

**P1.2** $I_{ref}=I_{out}(1+5/100)/4 = 2\times1.05/4=\mathbf{0.525}$ mA. The naive value 0.5 mA would leave the output 5% low.

**P1.3** Basic: $1/(1+2/50)=0.9615$, so −3.85%. Wilson: $(2500+100)/(2500+100+2)=0.99923$, so **−0.077%**, about 50 times better.

**P1.4** $R_E=0.02585\ln(25)/20\ \mu\text{A}=0.02585\times3.219/20\ \mu\text{A}=\mathbf{4.16\ k\Omega}$.

</details>

---

## 2. V<sub>BE</sub>-referenced current source (sense-resistor feedback)

This is the family your circuit ([schematic.png](schematic.png)) belongs to.

### 2.1 Circuit

```
    VCC
     │
     ├────────┐
     RB       │ C1
     │      ┌─┴─┐
     ├──────┤Q1 │  (pass / amplifier transistor)
     │ C2   └─┬─┘
   ┌─┴─┐      │ E1
   │Q2 ├──────┤
   └─┬─┘      Rs
     │        │
    GND ──────┴── GND
```

Q2's base is at the top of $R_s$, and its collector steals current from Q1's base.

### 2.2 Proof

At equilibrium Q2 conducts just enough to hold

$$V_{BE2} = I_{E1}R_s \;\Rightarrow\; \boxed{I_{out}\approx I_{E1}=\frac{V_{BE2}}{R_s}}$$

Now find how much this depends on supply and on Q2's own collector current. Since $V_{BE2}=V_T\ln(I_{C2}/I_S)$:

$$I_{out}=\frac{V_T}{R_s}\ln\frac{I_{C2}}{I_S}
\quad\Rightarrow\quad
\frac{\partial I_{out}}{\partial I_{C2}}=\frac{V_T}{R_s\,I_{C2}}$$

A **10× change** in $I_{C2}$ moves $V_{BE2}$ by only $V_T\ln10=59.5$ mV. The logarithm compresses supply variations enormously.

**Temperature.** $\dfrac{1}{I_{out}}\dfrac{dI_{out}}{dT}=\dfrac{dV_{BE2}/dT}{V_{BE2}}\approx\dfrac{-2\text{ mV}}{650\text{ mV}}=-0.31\%/\text{K}$. This is the weakness: the reference itself is $V_{BE}$.

### 2.3 The boosted-reference variant (your circuit)

Replace the bare $V_{BE2}$ with a larger reference built from a divider, as in your schematic. Writing KVL from V<sub>CC</sub> through the sensing PNP gives

$$V_{EB12}= (V_{D3}+I_{div}R_{27}) - I_{23}R_{23}
\;\Rightarrow\;
\boxed{I_{23}R_{23}=I_{div}R_{27}+(V_{D3}-V_{EB12})}$$

Two benefits over §2.2:

1. **The temperature coefficients cancel.** $V_{D3}$ and $V_{EB12}$ each move about −2 mV/K, so their difference stays flat (if they carry similar currents and share temperature).
2. **Only the mismatch matters.** In §2.2 the whole $V_{BE}$ (about 650 mV) drifts with temperature. Here only the residual $\Delta V = V_{D3}-V_{EB12}$ (tens of mV, from different junction currents) is uncancelled. It appears as a current error of $\Delta V/R_{23}$.

Residual-error example: $\Delta V=30$ mV across a 0.5 V reference drop gives 6%. The plain $V_{BE}$ source of §2.2 drifts 0.31%/K, so about 15% over 50 K.

### 2.4 Worked examples

**Example 2.1: Design a 10 mA source.** $V_{CC}=12$ V, β₁ = 100.

- $R_s=0.65/10\text{ mA}=65\ \Omega$.
- Choose $I_{C2}=0.4$ mA. $I_{B1}=0.1$ mA.
- $R_B=\dfrac{12-0.65-0.65}{0.4+0.1\text{ mA}}=\dfrac{10.7}{0.5\text{ mA}}=21.4\ \text{k}\Omega$.

**Supply sensitivity.** Vary $V_{CC}$ from 10 V to 14 V:

$I_{C2}$ goes from $(10-1.3)/21.4\text{k}-0.1\text{m}=0.307$ mA to $(14-1.3)/21.4\text{k}-0.1\text{m}=0.493$ mA, a ratio of 1.606.

$\Delta V_{BE2}=V_T\ln1.606=12.3$ mV, so $\Delta I_{out}=12.3\text{ mV}/65\ \Omega=0.19$ mA, which is **1.9%** for a 40% supply swing.

**Example 2.2: Your circuit at another current.** In [README.md](README.md), $V_{CC}=5$ V gives $I_C\approx24.7$ mA with $R_{23}=20\ \Omega$. Changing to $R_{23}=47\ \Omega$: $I_C = I_{div}R_{27}/R_{23}=0.241\text{ mA}\times2050/47=\mathbf{10.5\ mA}$.

### 2.5 Practice problems

**P2.1** Design a 20 mA source from a 9 V supply with β₁ = 100 and $I_{C2}=0.5$ mA. Find $R_s$ and $R_B$, and the power in $R_s$.

**P2.2** For the source of P2.1, estimate the change in $I_{out}$ when the temperature rises from 25 °C to 75 °C (use −2 mV/K).

**P2.3** Your circuit, 5 V supply: change $R_{23}$ to 100 Ω. What is $I_C$?

<details><summary>Answers</summary>

**P2.1** $R_s=0.65/20\text{ mA}=\mathbf{32.5\ \Omega}$. $I_{B1}=0.2$ mA, so $R_B=(9-1.3)/0.7\text{ mA}=\mathbf{11\ k\Omega}$. $P_{R_s}=0.65\times20\text{ mA}=\mathbf{13\ mW}$.

**P2.2** $\Delta V_{BE2}=-2\text{ mV/K}\times50=-100$ mV, so $\Delta I=-100\text{ mV}/32.5\ \Omega=-3.1$ mA, or **−15%**. This shows why the cancelled-reference variant of §2.3 is better.

**P2.3** $I_{div}=4.35/18.05\text{k}=0.241$ mA, $I_{div}R_{27}=0.494$ V, so $I_C=0.494/100=\mathbf{4.94\ mA}$.

</details>

---

## 3. PTAT / bandgap bias

### 3.1 Proof: the PTAT current

Take two transistors at **different current densities**. Either their areas differ by $N$ at equal currents, or their currents differ by $N$ at equal areas. The difference in base-emitter voltage is

$$\Delta V_{BE}=V_T\ln\frac{I_{C1}/I_{S1}}{I_{C2}/I_{S2}}=V_T\ln N$$

Self-biased core: Q1 (area 1) is diode-connected and Q2 (area $N$) has its base tied to Q1's. A resistor $R$ sits in Q2's emitter, and a mirror forces $I_1=I_2=I$:

$$V_{BE1}=V_{BE2}+IR \;\Rightarrow\; IR=V_{BE1}-V_{BE2}=V_T\ln N$$

$$\boxed{I=\frac{V_T\ln N}{R}}\qquad\blacksquare$$

### 3.2 Constant transconductance

With $I$ proportional to $V_T$, the transconductance of a transistor biased by it is

$$g_m=\frac{I}{V_T}=\frac{\ln N}{R}$$

$V_T$ cancels. $g_m$ depends only on a **resistor** and a **pure number**. A fixed-current bias has $g_m\propto1/T$.

**Temperature coefficient of the PTAT voltage:** $\dfrac{d(\Delta V_{BE})}{dT}=\dfrac{k}{q}\ln N = 86.17\ \mu\text{V/K}\times\ln N$.

### 3.3 Proof: the zero-tempco (bandgap) combination

Add a scaled PTAT voltage to a $V_{BE}$:

$$V_{REF}=V_{BE}+K\,V_T\ln N$$

Differentiating and setting to zero, with $dV_{BE}/dT\approx-2$ mV/K:

$$K\ln N\cdot 86.17\ \mu\text{V/K}=2\text{ mV/K}\;\Rightarrow\;K\ln N=23.2$$

$$V_{REF}\approx0.65+23.2\times0.02585=\mathbf{1.25\ V}$$

This is the silicon bandgap voltage (extrapolated $V_{G0}=1.205$ V, plus curvature terms). With $K=R_2/R_1$ and $N=8$ ($\ln N=2.079$), $R_2/R_1=11.2$. $\blacksquare$

Dividing $V_{REF}$ by a resistor gives a nearly temperature-flat current. Dividing $\Delta V_{BE}$ by a resistor gives the PTAT current of §3.1.

### 3.4 Worked examples

**Example 3.1: PTAT cell.** $N=8$, target $I=50\ \mu$A.

$\Delta V_{BE}=25.85\text{ mV}\times2.079=53.7$ mV, so $R=53.7\text{ mV}/50\ \mu\text{A}=\mathbf{1.075\ k\Omega}$. Then $g_m=2.079/1075=1.93$ mS.

**Example 3.2: Amplifier gain.** Use that cell to bias a common-emitter stage with $R_C=10$ kΩ:

$A_v=-g_mR_C=-\dfrac{\ln N\cdot R_C}{R}=-2.079\times\dfrac{10\text{k}}{1.075\text{k}}=\mathbf{-19.3}$

This holds over temperature as long as the resistors track. For comparison, a fixed 50 µA bias has $g_m\propto1/T$. From 300 K to 360 K, $V_T$ goes from 25.85 to 31.02 mV, so $g_m$ and the gain **fall by 16.7%**.

### 3.5 Practice problems

**P3.1** PTAT cell with $N=4$ and $R=2$ kΩ. Find $I$ at 300 K.

**P3.2** Design for $g_m=2$ mS with $N=8$. Find $R$ and $I$.

**P3.3** A stage with $R_C=5$ kΩ is PTAT-biased with $N=8$ and $R=2.15$ kΩ. Find the gain.

<details><summary>Answers</summary>

**P3.1** $I=25.85\text{ mV}\times\ln4/2\text{ k}=35.84\text{ mV}/2\text{ k}=\mathbf{17.9\ \mu A}$.

**P3.2** $R=\ln8/g_m=2.079/2\text{ mS}=\mathbf{1.04\ k\Omega}$. $I=g_mV_T=2\text{ mS}\times25.85\text{ mV}=\mathbf{51.7\ \mu A}$.

**P3.3** $A=\ln N\cdot R_C/R=2.079\times5000/2150=\mathbf{4.84}$ (magnitude, inverting).

</details>

---

## 4. Op-amp DC servo

### 4.1 Circuit

```
        ┌───────────── amplifier (gain A, non-inverting from Vc) ─────────────┐
 Vin ──(+)──► Σ ──► [ amp ] ──┬──► Vout                                       │
            ▲                 │                                               │
            │ Vc              R                                               │
            │                 │                                               │
            └── op-amp out ◄──┴── (−) op-amp ── C feedback ──┐                │
                              (+) ── Vref                     └────────────────┘
```

An inverting integrator ($R$ from $V_{out}$ to the op-amp's inverting input, $C$ in feedback) compares the amplifier's DC output with $V_{ref}$ and adds a correcting voltage $V_c$ at the amplifier's input (or bias point).

### 4.2 Proof: DC accuracy

The integrator has infinite DC gain: any constant error keeps $V_c$ ramping. At steady state the ramp must stop, which requires zero integrator input:

$$V_{out,DC}=V_{ref}+V_{os}+I_bR$$

In an ideal case, $V_{out,DC}=V_{ref}$. In practice the error is the op-amp's **input offset voltage** plus the bias-current drop. Nothing else in this report fixes the output DC level this exactly.

### 4.3 Proof: the loop is a high-pass filter

Let the amplifier be non-inverting from $V_c$ to $V_{out}$ with gain $A>0$, so that the inverting integrator closes a negative loop. With $V_{ref}=0$:

$$V_c=-\frac{V_{out}}{sRC},\qquad V_{out}=A\,(V_{in}+V_c)$$

Substitute:

$$V_{out}=A\,V_{in}-\frac{A}{sRC}V_{out}
\;\Rightarrow\;
V_{out}\left(1+\frac{A}{sRC}\right)=A V_{in}$$

$$\boxed{\frac{V_{out}}{V_{in}}=A\cdot\frac{s}{s+A/(RC)},\qquad f_c=\frac{A}{2\pi RC}}\qquad\blacksquare$$

Below $f_c$ the servo wins (and the DC gain is zero). Above $f_c$ the integrator output barely moves and the amplifier gain is $A$. This resolves the problem noted in the README, where an always-on feedback loop fights the signal.

### 4.4 Worked examples

**Example 4.1.** $A=20$ (non-inverting), want $f_c=1$ Hz, $R=1$ MΩ.

$C=\dfrac{A}{2\pi f_cR}=\dfrac{20}{2\pi\times1\times10^6}=3.18\ \mu\text{F}$. Use 3.3 µF, which gives $f_c=0.965$ Hz.

**Example 4.2: Error budget.** FET-input op-amp: $V_{os}=2$ mV, $I_b=100$ pA, $R=1$ MΩ.

Error $\approx2\text{ mV}+100\text{ pA}\times1\text{ M}=2.1$ mV. A bipolar op-amp with $I_b=100$ nA would add **100 mV**, which is why the servo uses a **FET-input** op-amp.

### 4.5 Practice problems

**P4.1** Servo for a non-inverting amplifier with $A=10$: $f_c=0.5$ Hz, $R=2.2$ MΩ. Find $C$.

**P4.2** A FET-input op-amp has $V_{os}=3$ mV, $I_b=50$ pA, $R=2.2$ MΩ. Find the worst-case DC output error.

**P4.3** If you double $C$ with everything else fixed, what happens to $f_c$ and to the settling time after power-on?

<details><summary>Answers</summary>

**P4.1** $C=10/(2\pi\times0.5\times2.2\times10^6)=10/6.91\times10^6=1.45\ \mu$F, so use **1.5 µF**.

**P4.2** $3\text{ mV}+50\text{ pA}\times2.2\text{ M}=3\text{ mV}+0.11\text{ mV}=\mathbf{3.11\ mV}$.

**P4.3** $f_c\propto1/C$, so it **halves**. The servo's time constant $RC/A$ doubles, so the output settles **twice as slowly** after power-on (a longer thump, but lower bass cut-off).

</details>

---

## 5. Tail current source (differential pair)

### 5.1 Circuit

```
        VCC           VCC
         │             │
        RC            RC
         │             │
  out1 ──┤             ├── out2
       Q1 ──┐       ┌── Q2
       ▲    │       │   ▲
      in1   └───┬───┘  in2
                │
            [ Itail ]
                │
               VEE
```

### 5.2 Proof: how the current divides

With both transistors at the same temperature and the same $I_S$:

$$\frac{I_{C1}}{I_{C2}}=e^{V_{id}/V_T},\qquad I_{C1}+I_{C2}=\alpha I_{tail}$$

Solve for $I_{C1}$:

$$\boxed{I_{C1}=\frac{\alpha I_{tail}}{1+e^{-V_{id}/V_T}},\qquad I_{C2}=\frac{\alpha I_{tail}}{1+e^{V_{id}/V_T}}}$$

At $V_{id}=0$ each takes half. The operating point is set by $I_{tail}$ alone, and $V_{BE}$ drift is common to both and cancels. $\blacksquare$

**Differential gain.** With $I_C=\alpha I_{tail}/2$ per side, $g_m=\alpha I_{tail}/(2V_T)$, so

$$A_{d,\text{diff-out}}=g_mR_C,\qquad A_{d,\text{single-ended}}=\tfrac12 g_mR_C$$

### 5.3 Proof: why a *current source* tail matters (CMRR)

For a common-mode input $V_{cm}$ the two halves are identical, and the tail node moves with the common-mode signal. By symmetry the current in each half is $i_c$ and the tail current change is $2i_c$. The tail resistance $R_{EE}$ gives

$$V_{cm}\approx 2i_cR_{EE}+i_c/g_m\approx 2i_cR_{EE}\quad(g_mR_{EE}\gg1)$$

so the single-ended common-mode gain is

$$A_{cm}=\frac{-i_cR_C}{V_{cm}}\approx-\frac{R_C}{2R_{EE}}$$

$$\boxed{\text{CMRR}=\left|\frac{A_d}{A_{cm}}\right|=\frac{g_mR_C/2}{R_C/(2R_{EE})}=g_mR_{EE}}\qquad\blacksquare$$

A resistor tail is limited by the supply voltage it can drop. A **current-source** tail has $R_{EE}=r_o=V_A/I$, which is far larger for the same headroom.

### 5.4 Worked examples

**Example 5.1: Q-point and gain.** $V_{CC}=12$ V, $I_{tail}=1$ mA, target $V_C=6$ V.

$I_C=0.5$ mA, so $R_C=6/0.5\text{ mA}=12$ kΩ. $g_m=0.5\text{ mA}/25.85\text{ mV}=19.3$ mS. Differential-output gain: $g_mR_C=\mathbf{232}$ (47.3 dB).

**Example 5.2: CMRR comparison.** $V_A=100$ V, $I_{tail}=1$ mA.

- Current-source tail: $R_{EE}=100$ kΩ, $\text{CMRR}=19.3\text{ mS}\times100\text{ k}=1934$ → **65.7 dB**.
- Resistor tail from −12 V: $R_{EE}\approx11.3$ kΩ, $\text{CMRR}=218$ → **46.8 dB**.

### 5.5 Practice problems

**P5.1** $V_{CC}=15$ V, $I_{tail}=2$ mA, target $V_C=7.5$ V. Find $R_C$, $g_m$ and the differential-output gain.

**P5.2** The tail source has $r_o=200$ kΩ. Find the CMRR for P5.1, in dB.

**P5.3** What differential input makes $I_{C1}/I_{C2}=3$? And what makes the ratio 10?

<details><summary>Answers</summary>

**P5.1** $I_C=1$ mA, so $R_C=\mathbf{7.5\ k\Omega}$. $g_m=1\text{ mA}/25.85\text{ mV}=\mathbf{38.7\ mS}$. $A_d=g_mR_C=\mathbf{290}$ (49.3 dB).

**P5.2** $g_mR_{EE}=38.7\text{ mS}\times200\text{ k}=7737$, which is **77.8 dB**.

**P5.3** $V_{id}=V_T\ln3=25.85\text{ mV}\times1.0986=\mathbf{28.4\ mV}$. For 10:1, $V_T\ln10=\mathbf{59.5\ mV}$.

</details>

---

## 6. V<sub>BE</sub> multiplier (rubber diode)

### 6.1 Circuit

```
   top ──┬──────────┐
         │          │ C
         R1      ┌──┴──┐
         │       │  Q  │
         ├─ B ───┤     │
         │       └──┬──┘
         R2         │ E
         │          │
  bottom ┴──────────┘
```

$R_1$ runs from collector to base and $R_2$ from base to emitter. The voltage across the transistor (top to bottom) is the bias voltage $V_{CE}$.

### 6.2 Proof

If $I_B$ is negligible, the current through $R_2$ is $V_{BE}/R_2$ and the same current flows in $R_1$:

$$V_{CE}=V_{BE}+I_{R1}R_1=V_{BE}+\frac{V_{BE}}{R_2}R_1$$

$$\boxed{V_{CE}=V_{BE}\left(1+\frac{R_1}{R_2}\right)}\qquad\blacksquare$$

**Including base current**, $I_{R1}=V_{BE}/R_2+I_B$, so $V_{CE}=V_{BE}(1+R_1/R_2)+I_BR_1$. For the simple formula to hold, the current through $R_2$ must be at least about 10× $I_B$.

**Temperature tracking.** The multiplier's tempco scales with the multiplier:

$$\frac{dV_{CE}}{dT}=\left(1+\frac{R_1}{R_2}\right)\frac{dV_{BE}}{dT}$$

This is exactly what a class-AB output stage needs. Two output transistors each lose about 2 mV/K as they heat, so the bias voltage must fall by about 4 mV/K to hold the quiescent current steady.

### 6.3 Thermal runaway if the bias is fixed

If the bias voltage is constant, then when the output devices warm by 1 K each loses 2 mV of $V_{BE}$, a combined 4 mV. The quiescent current grows by

$$e^{4\text{ mV}/25.85\text{ mV}}=1.17\;\;(+17\%\text{ per K})$$

More current means more heat and more current again. Emitter resistors limit this, but it is still the reason the multiplier transistor is mounted on the heat sink next to the outputs.

### 6.4 Worked example

**Example 6.1: Class-AB bias.** Two power transistors with $V_{BE}\approx0.60$ V at 20 mA, emitter resistors 0.22 Ω each, $I_Q=20$ mA.

$V_{bias}=2(0.60)+2(0.020\times0.22)=1.209$ V.

The multiplier transistor has $V_{BE}=0.62$ V, so $1+R_1/R_2=1.209/0.62=1.95$, giving $R_1/R_2=0.95$. Take $R_2=1$ kΩ and $R_1=950\ \Omega$.

Tempco check: $1.95\times(-2\text{ mV/K})=-3.9$ mV/K, which matches the −4 mV/K the output pair needs.

### 6.5 Practice problems

**P6.1** Need $V_{CE}=2.4$ V from a multiplier with $V_{BE}=0.6$ V. If $R_2=2.2$ kΩ, find $R_1$.

**P6.2** What is the tempco of the P6.1 multiplier?

**P6.3** $R_1=4.7$ kΩ, $R_2=1$ kΩ, $V_{BE}=0.62$ V. Find $V_{CE}$ (a) ignoring $I_B$, and (b) with $I_B=0.1$ mA. Comment.

<details><summary>Answers</summary>

**P6.1** $1+R_1/R_2=4$, so $R_1=3R_2=\mathbf{6.6\ k\Omega}$.

**P6.2** $4\times(-2)=\mathbf{-8\ mV/K}$.

**P6.3** (a) $0.62\times5.7=\mathbf{3.53\ V}$. (b) $I_{R1}=0.62+0.10=0.72$ mA, so $V_{CE}=0.62+4.7\text{k}\times0.72\text{ mA}=\mathbf{4.00\ V}$. Ignoring $I_B$ gives a 13% error, because $R_2$'s current (0.62 mA) is only 6× $I_B$. Lower $R_2$ (or raise the current) to fix it.

</details>

---

## 7. Active (current-source) load

### 7.1 Circuit

```
        VCC
         │
      ┌──┴──┐
      │ Q2  │ PNP current source (from a mirror)
      └──┬──┘
         ├────── Vout
      ┌──┴──┐
 Vin ─┤ Q1  │ NPN common-emitter
      └──┬──┘
        GND
```

### 7.2 Proof: gain is set by transistor physics

With an ideal current-source load, the small-signal load is just $r_{o2}$. The stage gain is

$$A_v=-g_{m1}\,(r_{o1}\parallel r_{o2})$$

Since $g_m=I_C/V_T$ and $r_o=V_A/I_C$, with the same $I_C$ through both transistors,

$$g_{m1}(r_{o1}\parallel r_{o2})=\frac{I_C}{V_T}\cdot\frac{(V_{A1}\parallel V_{A2})}{I_C}=\frac{V_{A1}\parallel V_{A2}}{V_T}$$

$$\boxed{A_v=-\frac{V_{A1}\parallel V_{A2}}{V_T}}$$

For equal Early voltages, $A_v=-V_A/(2V_T)$. **The gain is independent of $I_C$**, and the load costs no DC voltage drop. A resistor load $R_C$ with the same gain would need $R_C=r_o\parallel r_o$ and would drop $I_CR_C=V_A/2$ volts, which is impossible at 5 V. $\blacksquare$

### 7.3 The catch: the DC output is undetermined

Two ideal current sources in series disagree unless their currents are exactly equal. Any mismatch $\Delta I$ is absorbed by the output voltage moving through the combined resistance:

$$\Delta V_{out}=\Delta I\,(r_{o1}\parallel r_{o2})$$

Large $r_o$ means a small mismatch gives a large DC shift, until a transistor saturates. So an active load **needs a DC feedback loop** (common-mode feedback, or a servo as in §4, or a sense-and-correct stage like your Q12 loop) to set $V_{out}$.

### 7.4 Worked example

**Example 7.1.** $V_{A,n}=100$ V, $V_{A,p}=50$ V, $I_C=1$ mA.

$V_{A,n}\parallel V_{A,p}=33.3$ V, so $A_v=-33.3/0.02585=\mathbf{-1289}$ (62 dB). The combined output resistance is $r_o\parallel r_o=33.3$ kΩ.

A 1% current mismatch ($10\ \mu$A) shifts the output by $10\ \mu\text{A}\times33.3\text{ k}=\mathbf{0.33\ V}$. A 10% mismatch would shift it by 3.3 V, enough to saturate a transistor on a 5 V supply.

### 7.5 Practice problems

**P7.1** $V_{A,n}=120$ V, $V_{A,p}=60$ V, $I_C=0.5$ mA. Find $g_m$, $r_o\parallel r_o$ and $A_v$.

**P7.2** A 2% current mismatch in P7.1: what is the DC output shift?

**P7.3** The next stage has input resistance 100 kΩ. What does the gain of P7.1 become?

<details><summary>Answers</summary>

**P7.1** $g_m=0.5\text{ mA}/25.85\text{ mV}=19.3$ mS. $V_A\parallel V_A=40$ V, so $r_o\parallel r_o=40/0.5\text{ mA}=80$ kΩ. $A_v=-19.3\text{ mS}\times80\text{ k}=\mathbf{-1547}$.

**P7.2** $\Delta I=10\ \mu$A, so $\Delta V=10\ \mu\text{A}\times80\text{ k}=\mathbf{0.8\ V}$.

**P7.3** $R_{load}=80\text{ k}\parallel100\text{ k}=44.4$ kΩ, so $A_v=-19.3\text{ mS}\times44.4\text{ k}=\mathbf{-859}$. The gain falls by 44%, so put a buffer (emitter follower) after the stage.

</details>

---

## 8. Bootstrapped bias

### 8.1 Circuit

```
        VCC
         │
         R1
         ├──── J ──── R3 ──┬──── B (Q base) ◄── Vin
         R2     │          │
         │      │         ┌┴┐
        GND    Cb         │Q│ emitter follower
                │         └┬┘
                └──────────┤ E ── RE ── GND
```

The divider $R_1, R_2$ sets the DC bias at junction J. $R_3$ connects J to the base. The capacitor $C_b$ ties J to the **emitter**, so J follows the signal.

### 8.2 Proof: Miller-like multiplication of R₃

For signals, the voltage at J is the emitter voltage $v_e=A_vv_b$, where $A_v<1$ is the follower gain. The voltage across $R_3$ is only

$$v_b-v_e=v_b(1-A_v)$$

so the current drawn from the source through $R_3$ is $v_b(1-A_v)/R_3$. The effective resistance is

$$\boxed{R_{eff}=\frac{v_b}{i}=\frac{R_3}{1-A_v}}\qquad\blacksquare$$

For a follower with $A_v=0.98$, a 10 kΩ resistor looks like 500 kΩ. The divider $R_1\parallel R_2$ at J loads the low-impedance emitter, not the input.

**Low-frequency corner:** $C_b$ connects to the emitter (a low-impedance node), so it forms a high-pass with $R_1\parallel R_2$, with $f_L\approx 1/(2\pi(R_1\parallel R_2)C_b)$. The bootstrap only works above this frequency.

### 8.3 Worked example

**Example 8.1.** $\beta=100$, $I_C=1$ mA ($r_e=25.85\ \Omega$), $R_E=2$ kΩ with a 10 kΩ load, so $R_E'=R_E\parallel R_L=1.667$ kΩ.

- Follower gain: $A_v=R_E'/(R_E'+r_e)=1667/1693=0.9847$, so $1-A_v=0.0153$.
- Base input resistance: $R_{in,b}=(\beta+1)(R_E'+r_e)=101\times1693=171$ kΩ.
- Bootstrapped bias ($R_3=10$ kΩ): $R_3/(1-A_v)=655$ kΩ.
- Total: $R_{in}=171\text{ k}\parallel655\text{ k}=\mathbf{136\ k\Omega}$.
- Without bootstrap, with the 10 kΩ divider ($R_1\parallel R_2$) at the base: $171\text{ k}\parallel10\text{ k}=9.4$ kΩ.

Bootstrapping improves the input resistance by about **14×**.

**Choosing the capacitor.** For $R_1\parallel R_2=10$ kΩ and $f_L=10$ Hz: $C_b=1/(2\pi\times10\text{ k}\times10)=1.6\ \mu$F.

### 8.4 Practice problems

**P8.1** $A_v=0.995$ and $R_3=22$ kΩ. Find $R_{eff}$.

**P8.2** With $R_3=10$ kΩ you need $R_{eff}\ge1$ MΩ. What is the minimum follower gain?

**P8.3** Why does bootstrapping do nothing at DC?

<details><summary>Answers</summary>

**P8.1** $R_{eff}=22\text{ k}/0.005=\mathbf{4.4\ M\Omega}$.

**P8.2** $1-A_v\le10\text{ k}/1\text{ M}=0.01$, so $A_v\ge\mathbf{0.99}$.

**P8.3** At DC, $C_b$ is an open circuit, so J is held by the divider and $R_3$ has the full DC voltage across it. It is an ordinary bias resistor. The multiplication only exists for signals above $f_L$.

</details>

---

## 9. Comparison and selection guide

| Method | β dependence | Temperature behaviour | Supply sensitivity | Extra property | Cost |
|---|---|---|---|---|---|
| Fixed base resistor | $\propto\beta$ (S = 1) | Poor | High | none | 1 R |
| Emitter-degenerated divider | about 5% over 3× β | about −0.15%/K | Moderate | Simple | 3 R |
| Current mirror | $2/\beta$ (Wilson $2/\beta^2$) | Good if matched | $I_{ref}$ tracks supply | High $r_{out}$ | 2–3 BJT |
| $V_{BE}$ / sense-R source | very low | −0.31%/K (plain), flat (D3-cancelled) | Log-compressed | Low voltage drop | 2 BJT |
| PTAT / bandgap | very low | Constant $g_m$ (or flat I) | Very low (with regulation) | Constant gain | 4+ BJT |
| Op-amp servo | none | Op-amp offset drift | Rejects | **Exact DC output** | Op-amp + RC |
| Tail source (diff pair) | low | Cancels $V_{BE}$ drift | Depends on tail | High CMRR | 2 BJT + source |
| $V_{BE}$ multiplier | low | Tracks, scaled | Moderate | Thermal tracking | 1 BJT + 2 R |
| Active load | n/a (gain stage) | n/a | n/a | $A_v\approx V_A/V_T$ | 1–2 BJT |
| Bootstrap | n/a (input $R$) | n/a | n/a | $R_{in}\times\frac{1}{1-A_v}$ | 1 C |

**Which one to pick**

- Discrete single-stage amplifier on a small supply: **§2 sense-resistor feedback** (your circuit).
- Several bias currents from one reference, or an IC-style design: **§1 mirror**.
- Gain or bandwidth must not drift with temperature (RF, precision): **§3 PTAT**.
- DC-coupled audio, where the output must sit at 0 V: **§4 servo**.
- Differential input stage: **§5 tail source**.
- Class-AB output stage: **§6 multiplier**.
- Highest voltage gain per stage: **§7 active load** (plus a DC loop).
- High input impedance from a biased follower: **§8 bootstrap**.

---

## 10. Verifying in LTspice

Use these directives to check the β and temperature claims in each section.

```spice
; Sweep beta for a transistor
.model Qvar NPN(Is=1e-14 Bf={beta} Vaf=100)
.step param beta list 50 100 300

; Sweep temperature
.step temp -20 100 20

; Operating point only
.op

; Supply sweep for line regulation
.dc V1 8 16 0.1
```

**Suggested experiments**

1. Build the §1 basic and Wilson mirrors with the same $I_{ref}$. Step β and plot $I(\text{out})$. Compare with $1/(1+2/\beta)$ and $(\beta^2+2\beta)/(\beta^2+2\beta+2)$.
2. Build [schematic.png](schematic.png) and the §2.2 plain $V_{BE}$ source for the same current. Step `temp` and compare the −0.31%/K slope with the D3-cancelled version.
3. Build the §3 PTAT cell and plot $g_m=I_C/V_T$ versus temperature against a fixed-current bias.
4. Add the §4 servo to a gain stage and sweep AC from 0.01 Hz to confirm $f_c=A/(2\pi RC)$.

**Further reading:** Gray & Meyer, *Analysis and Design of Analog Integrated Circuits* (mirrors, PTAT, bandgap); Sedra & Smith, *Microelectronic Circuits* (biasing, differential pairs); Horowitz & Hill, *The Art of Electronics* (bootstrapping, servos, $V_{BE}$ multipliers).
