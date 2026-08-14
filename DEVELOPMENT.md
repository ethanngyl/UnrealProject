SpaceStationCoop — Development Guidelines
A working agreement for how this game gets built. The goal of this document is to keep the
project shippable at every stage, keep the code multiplayer-safe by default, and protect the one
thing that matters: four friends laughing while the station falls apart.

1. Design Pillars
Every feature must serve at least one pillar. If it serves none, cut it.
1. Chaos is the content. The fun comes from things going wrong at the worst time, not
from mastering deep systems. When choosing between simulation depth and comedic
failure, choose comedy.
2. Not enough hands. Four players should always have five problems. Inside jobs (power,
life support) compete with outside jobs (samples, hazards). Never let the crew feel
comfortably staffed.
3. Everything is shared. One power budget, one oxygen pool, one station. Your mistake is
everyone's problem — that's what makes people yell at each other affectionately.
4. The outside is a gamble. EVA trips have variable outcomes: riches, debris, aliens, or
nothing. Players should always be tempted into "one more trip."
5. Every session has a shape. Maintenance is the loop; contracts are the reason. Jobs
must compete with keeping the station alive — never be things you do once the station
is stable. A contract that doesn't pull hands away from a failing system isn't a contract,
it's a chore.
Tone check: if a feature description doesn't sound funny when it fails, redesign the failure state
before building it.

2. Game Structure — Shifts & Contracts
The overarching goal that maintenance serves:
-
-

The crew owes a debt on the station to a comically evil corporation. Paying it off is the
win condition.
Play is organized into shifts: self-contained runs of roughly 3–5 contracts. A shift ends in
payout (survived, quota met), or catastrophe (station lost). Run-based, roguelite-flavored
— easy to balance, natural fit for session-based co-op.

-

-
-

Contracts are randomized jobs accepted mid-shift: collection ("8 units of Glowy Rock,
do not ask why"), fabrication (run a power-hungry machine that strains your own grid),
hospitality (keep a VIP/alien guest alive while everything breaks), salvage (strip a
passing derelict before it drifts off), and sketchy high-pay jobs that obviously contain a
mid-contract disaster.
Escalation comes from the debt: later shifts demand bigger quotas, which demand riskier
contracts, which demand more neglect of the station.
Design test for every contract: does fulfilling it force players to choose between the job
and the station? If it can be done comfortably after stabilizing, redesign it.

Contracts are data, not code: a UDataAsset definition (objective type, quantity, time limit,
payout, complication) consumed by a replicated ContractManager on the GameState. Adding
a contract should never require a programmer.

3. Scope Philosophy
-
-

-
-

Cut features, not corners. A small game that works beats a big game that almost
works.
The vertical slice (movement + one degrading system + one EVA loop + one hazard)
must be fun with grey boxes and capsules before any content expansion. If it isn't fun
ugly, it won't be fun pretty.
New feature ideas go into IDEAS.md in the repo, not into the sprint. Review the list only
at milestone boundaries.
Default answer to "should we add X?" during a milestone is no — write it down and
finish the milestone.

4. Milestone Roadmap
Each milestone ends with a build another person can play. No milestone is "done" until it's
been played by 2+ people in a networked session.
Milestone

Goal

Done when…

M0 — Foundation

Project compiles, 4 players
join a listen server, run
around a grey-box room

4 PIE windows, everyone
sees everyone move

Milestone

Goal

Done when…

M1 — Keep It Running

Power/O2 drain, degrading
generator, repair panel,
minimal HUD

A 4-player crew can survive 5
minutes only by actively
repairing

M2 — Go Outside

Airlock, EVA drift movement,
asteroid samples, sample
return/scoring

The inside/outside staffing
dilemma is felt in playtests

M3 — Take the Job

ContractManager, data-driven A full shift can be played start
contract defs, one collection
to finish: accept → scramble
contract, shift win/fail screen
→ deliver → payout or blow
up

M4 — It Gets Worse

First hazards: debris impacts
that damage systems;
escalation tied to debt/quota
across shifts

Sessions end in dramatic
failure or narrow survival, not
boredom

M5 — The Goofy Pass

Physics props, ragdoll/flail
moments, silly interactions,
sound

Playtesters laugh without
being prompted

M6 — More Jobs & Alien(s)

2–3 more contract archetypes Contract variety carries
(fabrication, salvage,
repeat sessions; the alien
sketchy); one outside threat
creates stories players retell
with simple behavior

M7 — Polish & Package

Menus, sessions/join flow,
debt/difficulty curve, art pass

A stranger can download a
build and play without you in
the room

Rules of the roadmap:
-
-
-

Milestones ship in order. No alien work while M1 is broken.
Timebox each milestone. If it overruns badly, cut its scope, not the schedule.
After every milestone: a short written retro — what was fun, what wasn't, what got cut.

5. Technical Standards (Unreal Engine)
Networking rules — non-negotiable
1. The server owns all state. Clients never mutate gameplay state directly; they send
RPCs requesting actions. If a variable affects gameplay, it is server-authoritative and
replicated.
2. Every feature is tested networked from its first commit. PIE settings: Play As Listen
Server, 4 players. A feature that only works single-player does not exist.
3. Validate on the server. Any Server RPC re-checks range, state, and permissions.
Assume clients lie (or lag, which looks the same).
4. Follow the golden path proven by RepairPanel: client trace → Server RPC → server
validates & executes → replicated state → OnRep → UI/FX events.
5. Cosmetic-only effects (sounds, particles) go through multicasts or OnRep hooks —
never gameplay logic in multicasts.

C++ / Blueprint split
-
-
-

C++: simulation and state — resource systems, StationSystemComponent-style
logic, replication, RPCs, base classes.
Blueprints: content and feel — subclasses wiring meshes/sounds/UI, tuning values,
one-off level scripting, UI widgets.
Expose tuning values as UPROPERTY(EditAnywhere) — designers (i.e., future you)
tune in-editor, not in code.

Code conventions
-
-
-
-
-

Prefix project classes SS (ASSCharacter, ASSGameState). One class = one job.
No magic numbers — named UPROPERTY fields or constants.
Events over polling: use delegates (OnPowerChanged) rather than checking values in
Tick.
Guard every pointer that can be null (GetOwner(), casts, inspector references).
Folder layout mirrors the starter structure: Core/, Player/, Systems/,
Interaction/, Hazards/. New categories only when a folder exceeds ~8 classes.

Performance hygiene
-
-

Prefer timers and events to per-frame Tick. If a class must tick, ask whether it can tick at
a reduced rate.
Replicate the minimum: state, not effects; quantize where precision doesn't matter.

6. Version Control Workflow
-

-
-
-

-

Git + Git LFS from day one. Unreal .gitignore excludes Binaries/,
Intermediate/, Saved/, DerivedDataCache/. LFS tracks *.uasset, *.umap,
and all art/audio source.
main is always playable. Feature work happens on short-lived branches
(feature/eva-tether), merged when the feature works in a 4-player session.
Commit after each working feature, with messages that say what changed for the player
("Debris now damages the generator it hits"), not "fixed stuff".
Binary assets don't merge: only one person edits a given .umap/.uasset at a time.
Coordinate before touching shared maps; prefer many small sublevels/assets over one
giant one.
Tag every milestone build (m1-keep-it-running) so any playable version can be
recovered.

7. Playtesting Cadence
-
-
-
-

Weekly networked playtest, even mid-milestone, even if broken. Ten minutes of real
play beats an hour of speculation.
Watch for the two target emotions: productive panic (too much to do) and laughter at
failure. If a session produces neither, that's a design bug — file it like one.
After each test, write down: the funniest moment, the most confusing moment, the
moment someone disengaged. Fix confusion first; amplify the funny.
From M2 onward, test with at least one player who hasn't played before — familiarity
hides usability problems.

8. Definition of Done (any feature)
A feature is done when all of these are true:
 Works in a 4-player listen-server session (host and client perspectives checked)
 Server-authoritative; client input goes through validated RPCs
 Late-joining or reconnecting players see the correct state (OnReps handle initial sync)
 Has failure feedback everyone can see/hear (chaos that's invisible isn't funny)
 Tuning values exposed to the editor, no magic numbers
 Committed with a player-facing message; main still playable

9. Anti-Goals
Things this project deliberately does not do — write them down so future-you doesn't relitigate
them at 2 AM:
-
-
-
-

-
-
-

No deep simulation (wiring diagrams, atmospherics per-tile). Barotrauma exists; this isn't
it.
No PvP or traitor mechanics — pure co-op keeps the tone friendly.
No dedicated-server infrastructure before the game is fun. Listen server is enough until
M7.
No station upgrades / career-ladder progression until the shift loop is proven fun.
Upgrades are a content treadmill; run-based shifts with a debt quota give escalation
almost for free. Revisit only after M6.
No hand-authored contract scripting — contracts stay data-driven, or the content pipeline
dies.
No custom-engine detours: engine curiosity goes into StructSquad, not this repo. This
project rides Unreal's rails on purpose.
No art pass before its milestone. Grey boxes until the mechanics earn better.

