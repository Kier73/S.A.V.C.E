# Dynamic local-to-global observation: a research programme

**Status:** Mathematical synthesis and formalization agenda. The future-observer quotient is formalized in `VLMath.Core.FutureObserver`; the dynamic-sheaf connection below is a proposed extension, not yet a Lean theorem.

## 1\. Two independent failure modes

The ecosystem now contains two exact ways in which an apparently adequate representation can fail.

### Temporal insufficiency

Let (X) be a source state space, (A) an action alphabet, and (T\_a:X\\to X) a declared deterministic transition for each action. Let (P\_i:X\\to Y\_i) be an observer family. The all-future observer kernel is

\[ x\\sim\_{P,A}y \\quad\\Longleftrightarrow\\quad \\forall w\\in A^\*,;\\forall i,; P\_i(T\_w x)=P\_i(T\_w y). \]

A present-time observer quotient may identify (x) and (y), even though a permitted future action separates them. The current quotient then does not support the declared transition. The formalized future kernel is the greatest transition-stable relation contained in the present observer kernel.

### Local-to-global inconsistency

Let (G=(V,E)) be an observer/overlap graph. Each vertex (v\\in V) carries a local vector-space stalk (C\_v), each edge (e\\in E) carries an agreement stalk (C\_e), and the endpoint restrictions are linear maps

\[ r\_{v\\to e}:C\_v\\to C\_e. \]

The global 0-cochain space is (C^0=\\bigoplus\_{v\\in V}C\_v), and the edge 1-cochain space is (C^1=\\bigoplus\_{e\\in E}C\_e). With a chosen orientation, the coboundary is

\[ (\\delta^0 x)*e \=r*{\\mathrm{head}(e)\\to e}(x\_{\\mathrm{head}(e)}) \-r\_{\\mathrm{tail}(e)\\to e}(x\_{\\mathrm{tail}(e)}). \]

A compatible global section is an (x\\in C^0) with (\\delta^0x=0). With measured offsets (c\\in C^1), a section satisfying the observed affine agreements exists exactly when

\[ c\\in\\operatorname{im}\\delta^0. \]

The obstruction is the class of (c) in (C^1/\\operatorname{im}\\delta^0), the degree-one cohomology of this two-term complex. A nonzero class says the local constraints cannot be glued into one global assignment. A dual witness (y\\in\\ker((\\delta^0)^\*)) with (\\langle y,c\\rangle\\ne0) certifies the failure without trusting the solver that found it.

These failures are different. A set of local views can be internally consistent yet lose distinctions that matter later. Conversely, every local view can be individually meaningful while the overlaps are mutually inconsistent, so there is no global state to evolve.

## 2\. A dynamic sheaf as a chain of local Grounds

The natural synthesis is not to call both failures “invariants.” It is to let the spatial compatibility system itself evolve.

At each logical time (t), take a two-term cochain complex

\[ C\_t^0\\xrightarrow{\\delta\_t^0}C\_t^1. \]

For every admitted action (a\\in A), introduce linear maps

\[ U\_{a,t}^0:C\_t^0\\to C\_{t+1}^0, \\qquad U\_{a,t}^1:C\_t^1\\to C\_{t+1}^1 \]

satisfying the commuting-square condition

# \[ \\boxed{ \\delta\_{t+1}^0,U\_{a,t}^0

U\_{a,t}^1,\\delta\_t^0. } \\tag{DLS-1} \]

This is a cochain map. It has two immediate consequences.

1. A global section remains global: if (\\delta\_t^0x=0), then (\\delta\_{t+1}^0(U\_{a,t}^0x)=0).  
2. The action induces a map on obstruction classes: \[ H\_t^1\\to H\_{t+1}^1, \\qquad \[c\]\\mapsto\[U\_{a,t}^1c\], \\quad H\_t^1:=C\_t^1/\\operatorname{im}\\delta\_t^0. \]

The second statement follows because (DLS-1) sends coboundaries to coboundaries. Thus an obstruction is not merely a one-time error message: its class has its own dynamics. Depending on the induced map, an incompatibility may persist, transform, or be annihilated. If the induced map on (H^1) is invertible, a nonzero obstruction cannot disappear under that action. If it is nilpotent on a component, that component can be erased after finitely many steps. These are conditional algebraic statements, not empirical claims about a particular network.

For an affine overlap system (\\delta\_t^0x=c\_t), the same construction applies to differences and to the obstruction class. A complete treatment must keep the affine offset and the linearized cochain map separate; the commuting-square identity alone is a statement about the linear part.

## 3\. Apply the future quotient to globally consistent states

Let

\[ \\Gamma\_t:=\\ker\\delta\_t^0 \]

be the vector space of zero-offset global sections, or more generally let (\\Gamma\_t(c\_t)) be a nonempty affine solution space for a declared offset. Because each (U\_{a,t}^0) is a cochain map, it restricts to a transition on global sections.

Now choose a family of task observers (P\_i) on the global section state. The all-future kernel on (\\Gamma\_t) is

\[ x\\approx y \\quad\\Longleftrightarrow\\quad \\forall w\\in A^\*,;\\forall i,; P\_i(U\_wx)=P\_i(U\_wy). \]

This produces a predictive quotient of the *globally compatible* state space. The resulting construction composes two questions in the right order:

- Cohomology asks whether the distributed local descriptions can be glued at all.  
- Future-observer equivalence asks which distinctions between valid global descriptions can matter to any permitted future observation.

The quotient is not a substitute for the sheaf obstruction. One cannot repair a nonzero global inconsistency merely by quotienting state distinctions: first establish what is being glued, and preserve the obstruction certificate if gluing fails.

## 4\. Cross-repository evidence and implementation correspondence

The mathematical pieces already have concrete counterparts:

| Layer | Existing work | Mathematical role |
| :---- | :---- | :---- |
| Local/global compatibility | VLD `src/vld/navigation/sheaf.py`; Buildout `src/vl_observer/sheaves.py` and `cochain.py` | Exact coboundary, global sections, (H^1) obstruction and dual witness |
| Evolving local structure | Buildout `src/vl_observer/dynamic_sheaf.py` | Versioned sheaf edits, exact synchronization, content-addressed snapshots |
| Predictive state quotient | VL-Math `VLMath.Core.FutureObserver`; Buildout `adaptive.py` and `contextual.py` | All-future Moore equivalence and transition-stable quotient |
| Linear predictive coordinates | Buildout `affine_observable_quotient`; Navigable-Compute NCR-006/007 | Pullback-closed row spaces and exact finite-dimensional coordinates |
| Observation acquisition | VLD TRACE-001/002; E-CPU ONP-001; VL-I TDL-006 | Candidate-law evidence, active feature selection, admitted/authenticated source measurements |

These are complementary layers, not independent proofs of the same proposition. In particular, the local dispatch graph used for authorization is not automatically the physical network route; a source-bound observation is not automatically a proof that an inferred law is the true external transition; and a digest is an identifier, not a semantic certificate.

## 5\. Formalization agenda

The next Lean development should target small algebraic lemmas first, without importing the implementation details of the Python repositories.

1. **Chain-map preservation.** For maps (d:C^0\\to C^1), (d':D^0\\to D^1), (U^0:C^0\\to D^0), and (U^1:C^1\\to D^1), prove that (d'U^0=U^1d) maps (ker d) into (ker d') and (operatorname{im}d) into (operatorname{im}d'). Construct the induced map on quotient spaces and prove its representative law.  
2. **Obstruction dynamics.** Formalize persistence under invertible induced cohomology maps and finite extinction under nilpotence. Give an exact small-field counterexample for each.  
3. **Global-section transition systems.** Restrict a family of action-labelled cochain maps to the global-section carriers and apply the future-observer construction there.  
4. **Affine gluing.** Add nonzero edge offsets and source anchors without conflating the affine solution torsor with the linear cohomology vector space.  
5. **Evidence boundary.** Keep source identity, measurement provenance, and law-admission witnesses outside the purely algebraic theorem, then prove the algebraic transition contract against an admitted Ground.

The intended outcome is a dynamic local-to-global theory for Virtual Grounds: it can say whether local descriptions agree, how incompatibility propagates, and which distinctions among globally valid states remain necessary for all future operations.