



Yakuza Dominance
A character-driven yakuza hierarchy and organization management simulation.

1. Game Overview
Yakuza Dominance is a management and simulation game centered around the rise, management, expansion and survival of a Japanese criminal organization.

The player manages a yakuza organization through its hierarchy, members, subordinate families, crews, territory, finances, internal politics and relationships with rival organizations.

The central focus is the organization itself and the people who compose it.

The game aims to combine:

Organizational and hierarchical management.
Character-driven emergent storytelling.
Territorial expansion and competition.
Internal politics, loyalty and betrayal.
Leadership, appointments and succession.
Financial management and criminal operations.
The intended experience is a living organization in which individual characters, their ambitions and their relationships generate stories naturally through the simulation.

2. Design Philosophy
2.1 Modular and Data-Driven Design
The simulation should be modular, loosely coupled and data-driven.

Game rules, organizational structures, ranks, scenarios and content should be configurable without requiring unrelated systems to be rewritten.

Scenario-specific information must not be hardcoded into general simulation systems.

JSON is the initial format for scenario and configuration data.

2.2 Scalability
The long-term ambition is to simulate large criminal organizations, multiple competing factions and extensive character networks.

However, development should prioritize a small and manageable prototype.

Systems should be designed with future scalability in mind without implementing unnecessary complexity prematurely.

2.3 Character-Driven Simulation
Characters are central to the experience.

Their abilities, personalities, ambitions, relationships, loyalty and decisions should influence organizational development.

The simulation should generate interesting situations through interactions between characters and organizations rather than relying entirely on scripted events.

3. Initial Scope and Scenario
The initial prototype will remain local rather than attempting to simulate all of Japan.

Starting scenario:

Location: Namba, Osaka, Japan.
Starting year: 1946.
Starting month: January.
Setting: Post-war reconstruction period.
The initial simulation will contain a manageable number of districts, organizations and characters.

The world can expand in later development.

4. Characters
4.1 Character Simulation Scope
During the initial prototype, only gang members will be individually simulated.

There will be no general civilian population or independently simulated unaffiliated characters.

Important non-member characters, such as police officials, politicians, lawyers and accountants, may be introduced in later development.

4.2 Character Creation and Recruitment
Characters are created when an existing gang member is ordered to recruit.

Recruitment takes one month and resolves at the end of the month.

The number and quality of recruits depend on the recruiting character's relevant abilities, particularly leadership and other recruitment-related attributes.

There is no pre-existing population of recruitable civilian characters in the initial prototype.

4.3 Character Identity
Character records contain their personal identity and basic information.

Examples include:

Character ID.
Family name.
Given name.
Birth month.
Birth year.
Location.
Living status.
Japanese names use family-name-first ordering.

Dates use month-before-year ordering.

Characters do not have ordinary civilian occupations. Their simulated role is defined by their membership, rank, leadership responsibilities and organizational assignments.

5. Organizations
5.1 Organization Types
The initial organization types are:

YAKUZA
BOSOZOKU
Bosozoku organizations are intended to be genuine alternatives to yakuza organizations, with distinct mechanics rather than simply different names.

5.2 Organizational Structures
There are three organizational structures:

Structure	Description
BOSS_HOUSE	An independent organization led by a Kaicho
VASSAL_HOUSE	A subordinate family led by a Kumicho
VASSAL_CREW	An operational crew belonging to a house
A Boss House has no parent organization.

A Vassal House must belong to another house.

A Vassal Crew cannot have subordinate organizations.

5.3 House Hierarchy
The maximum house hierarchy has three levels:

Boss House.
First-tier Vassal House.
Second-tier Vassal House.
A second-tier Vassal House cannot create another Vassal House.

First-tier Vassal Houses may establish second-tier Vassal Houses only when their leader satisfies the required eligibility conditions and receives Kaicho approval.

5.4 House Leadership
The leaders of houses are:

Kaicho: Leader of a Boss House.
Kumicho: Leader of a Vassal House.
A character can lead only one house.

A Kumicho remains formally affiliated with their immediate superior organization while running their own house.

For example, a Kumicho may hold the formal rank of Senior Kanbu in the parent Boss House while operating their own Vassal House.

Their own house members belong to that Vassal House. They are not counted as members of the Boss House's direct operational HQ command.

The same principle applies to deeper levels: a Kumicho's formal affiliation is with their immediate superior house.

5.5 House Creation Eligibility
Senior Kanbu is the minimum rank required to lead a Vassal House.

Only designated senior executives and Shateigashira may qualify for house leadership, subject to Kaicho approval.

The eligible leadership positions in a Boss House are:

Position	Available house leadership seats
Wakahosa	3
Wakagashira	1
Shateigashira	3
Total	7
These are potential eligibility positions, not guaranteed grants of independent houses. Holding an eligible position does not automatically grant permission to establish a house.

A house leader must receive authorization before establishing a subordinate house.

6. Crews and Headquarters
6.1 Crews
Crews are operational command subdivisions belonging to houses.

They are not independent houses and do not have their own separate membership hierarchy.

Crew members remain members of their parent house.

A crew is led by a Socho, who is responsible for directing its members and executing assigned operations.

A crew leader's command assignment does not automatically make them the leader of an independent organization.

6.2 HQ Crew
Every newly founded house begins with an HQ crew.

The initial members of the house form its HQ crew.

The HQ is the house's own operational crew, not the house itself.

Its name follows this format:

OrganizationName + HQ

Example: Sato-gumi HQ.

As the house grows, it may establish additional crews.

6.3 HQ Leadership
The Kaicho or Kumicho may personally lead their house's HQ crew.

Alternatively, they may appoint a Fuku-Honbucho to command the HQ in the field.

When the Fuku-Honbucho is appointed:

They command the HQ crew during field operations.
They direct the HQ members and operational activities.
They carry out field orders on behalf of the Kaicho or Kumicho.
They do not become the head of the house.
They do not automatically gain authority over subordinate houses or other crews.
The house leader remains the house leader even when another character commands the HQ in the field.

A house leader may eventually decide not to maintain a personal HQ crew if subordinate houses and tribute income make direct field operations unnecessary.

A newly founded house must nevertheless begin with an HQ crew.

7. Membership, Ranks and Lineage
7.1 Membership
Every gang member has an organizational membership.

Membership records represent the character's relationship with their organization, including their rank, lineage and relevant membership progression.

A character's operational home organization must be distinguished from their formal affiliation with their immediate superior organization.

This prevents characters such as subordinate Kumicho from being incorrectly counted as direct operational members of their superior's HQ.

7.2 Linear Ranks
The standard linear rank progression is:

Associate → Wakashu → Kanbu → Senior Kanbu

Associate
An Associate is a probationary member who has not yet received the first sake-cup ceremony.

Associates work and receive assignments like other members.

After completing enough jobs, an Associate may become a Proven Associate.

A Proven Associate becomes eligible for initiation, but this does not guarantee that the boss will offer the ceremony.

The boss may refuse initiation based on the character's abilities, traits, personal preferences or other considerations.

A Proven Associate who remains uninitiated for an extended period may eventually decide that there is no future for them in the organization and voluntarily leave without penalties. The exact waiting period is yet to be determined.

Wakashu
Wakashu is the first official rank.

A member receives this rank through the first sake-cup ceremony and becomes part of the boss's child lineage.

Kanbu
Kanbu is a promotion from Wakashu.

A Kanbu may be appointed Socho of a crew.

However, Kanbu alone is insufficient for establishing a Vassal House.

Senior Kanbu
Senior Kanbu is the next linear promotion.

It represents a proven and trusted member who has reached the stage where they may pursue higher organizational responsibilities.

Senior Kanbu is the branching point for the special-rank system.

7.3 Lineage
There are two organizational lineages:

Child Line (Kobun Line)
Brother Line (Shatei Line)
Lineage is separate from rank.

The first sake-cup ceremony establishes the child relationship.

The brother-cup ceremony transitions an existing Senior Kanbu from the child line to the brother line.

The two lineages have different special-rank eligibility and different succession implications.

7.4 Special Ranks
After Senior Kanbu, members do not follow another fixed linear promotion ladder.

Instead, they may receive special ranks through appointment.

Special ranks are actual membership ranks and must be displayed as the character's current rank in the family chart and membership tables.

A member does not need to hold every other special rank before receiving another.

For example, a Senior Kanbu may be appointed directly as Wakagashira without first becoming Wakahosa.

Eligibility for special ranks depends on lineage.

Child-Line Special Ranks
Child-line members may receive:

Fuku-Honbucho

HQ field commander.
Commands the house's HQ crew in the field on behalf of the Kaicho or Kumicho.
Cannot establish or lead a separate crew or house.
Wakahosa

Deputy leadership position beneath the Wakagashira.
Has three potential Vassal House leadership seats in a Boss House.
Wakagashira

Captain and underboss of the house.
The designated heir of the house.
Has one potential Vassal House leadership seat in a Boss House.
These special ranks are assigned directly rather than acquired through sequential promotion.

Brother-Line Special Ranks
A Senior Kanbu may be offered the brother-cup ceremony by the boss.

Upon accepting:

The member becomes Shatei.
Their lineage changes from child to brother.
They become eligible for brother-line special ranks.
Honbucho

Responsible for internal administration and day-to-day management of the house.
Helps the Kaicho or Kumicho manage internal affairs.
May have their own crew or house, subject to normal eligibility and authorization rules.
Shateigashira

Senior brother and senior leadership figure.
Broadly equivalent in organizational importance to the Wakagashira.
Provides a counterbalance to the child-line leadership.
Has three potential Vassal House leadership seats in a Boss House.
May serve as a fallback successor when no eligible child-line successor exists.
Kaikei

Financial advisor.
Improves the effectiveness of the organization's external accountant.
Shingiin

Legal and political advisor.
Improves the effectiveness of the organization's external lawyer.
Komon

Advisor responsible for organizational happiness and loyalty.
Three positions are available.
Senior Komon

The most experienced and senior advisor.
Provides broad organizational guidance.
Advises the Honbucho and other senior executives.
Brother-line advisor ranks have office-based responsibilities rather than field-command responsibilities. These advisor ranks cannot establish or lead their own crews or houses.

Fuku-Honbucho is not a brother-line advisor: it is a child-line rank with an operational field-command role and cannot establish or lead a separate crew or house.

7.5 Special-Rank Rules
The special-rank system must support:

Direct appointment to eligible special ranks.
Different eligibility based on lineage.
Rank-specific responsibilities and restrictions.
Rank-specific organizational bonuses.
Rank-specific leadership and command permissions.
Seat limits for positions eligible to establish Vassal Houses.
Special ranks must not be implemented as a sequential promotion ladder.

Fixed seat limits and vacancy tracking are intended to be handled by a future Post Management System. The current membership appointment logic checks lineage eligibility; it does not yet enforce seat availability or appointment authority.

8. Organizational Authority and Delegation
8.1 Separation of Formal Affiliation and Operational Command
Formal membership and operational command are different concepts.

A Kumicho may formally belong to their immediate superior organization while operationally commanding their own house.

Their own house members belong to their house, not to the superior house's direct HQ roster.

The family tree should represent the formal hierarchy, while operational rosters should represent actual command and field assignments.

8.2 Delegation
The Kaicho delegates strategic objectives to subordinate Kumicho.

The Kumicho determines how to execute those objectives and commands their own house.

The same principle applies further down the hierarchy.

Crew leaders receive operational orders from house leadership and direct their crew members.

A superior should not need to directly manage every subordinate member.

Crews continue following their existing standing orders when no new orders are issued.

8.3 Authority Restrictions
Vassal Houses have meaningful internal autonomy.

Crews have substantially less autonomy and are operational subdivisions rather than independent organizations.

A Vassal Crew cannot create subordinate organizations.

A Vassal House cannot establish further houses beyond the permitted hierarchy depth.

9. Command Capacity, Legitimacy and Loyalty
9.1 Command Capacity
A leader's ability to manage people and subordinate units depends on factors such as:

Organizational skill.
Leadership.
Traits.
Rank.
Special-rank responsibilities.
Legitimacy.
Bosses do not have a global hard cap on their total number of men.

Instead, command capacity determines how many members and subordinate units a leader can effectively manage.

9.2 Legitimacy
Legitimacy modifies a character's potential command capacity by a percentage.

It does not directly determine the total number of members in a house.

The distinction is:

Command capacity: How many members and units a leader can effectively manage.
Actual membership: How many members the organization currently has.
Legitimacy: How much of the leader's potential capacity they can effectively use.
Loyalty: How willing members are to remain loyal and follow orders.
Rank and special-rank appointments may increase a character's base command capacity.

Legitimacy then modifies that potential capacity.

9.3 Mismanagement and Legitimacy Loss
A leader who withholds tribute, skims organizational money or otherwise violates obligations may lose legitimacy.

A loss of legitimacy reduces effective command capacity.

If the organization exceeds the leader's effective capacity, members may gradually lose respect and loyalty and eventually leave.

Excess members should not be removed immediately.

The system should represent the gradual consequences of poor leadership.

Exact formulas and balance values remain to be determined.

10. Succession
10.1 Child and Brother Line Succession
The child line is the normal succession line.

The brother line is normally excluded from succession and serves as a fallback when no eligible child-line successor exists.

The Wakagashira is the designated heir.

Shateigashira may serve as a fallback successor if the child line has no suitable candidate.

10.2 Vassal House Succession
When a Vassal House receives a new Kumicho, the Kaicho may offer the new leader a Senior Kanbu cup in the parent organization.

If accepted:

The new Kumicho becomes Senior Kanbu in the parent organization.
If refused:

They remain Kanbu in the parent organization.
Their legitimacy among their own members is reduced.
Their leadership effectiveness is reduced.
The Kaicho may make the offer again later unless they decide never to offer it.

10.3 Enforced Succession
The Kaicho may enforce succession in a Vassal House.

However, interfering directly in a subordinate house's succession causes opinion penalties with the other Vassal House leaders.

11. Vassalage and Allegiance
A powerful Boss House may acquire Vassal Houses through several means.

A smaller organization may voluntarily submit to a powerful house in exchange for protection.

A powerful house may also pressure or coerce another organization into submission through conflict.

A subordinate house may attempt to transfer allegiance to another superior organization.

A Vassal House may also declare independence, potentially provoking retaliation.

The superior organization retains ultimate authority over delegated territory and may reassign jurisdiction.

12. Rengo
A Rengo is a confederation of independent Boss Houses.

It is not an ordinary Vassal House hierarchy.

12.1 Formation
A new Rengo may form when a powerful and aggressive family threatens smaller independent families in a city or region.

The smaller families have several options:

Submit to the powerful family.
Seek protection from another powerful family and become its vassals.
Form a Rengo with at least two other independent Boss Houses.
A Rengo must have at least three member Boss Houses.

Member houses remain independent and do not become vassals of the Rengo leader.

12.2 Council and Voting
Each member family receives one council vote.

The leader family also receives one ordinary vote, but its vote counts as two in a tie-break.

Abstentions do not count toward the vote.

Votes may be influenced at the time of voting.

12.3 Leadership
The Rengo leader handles minor decisions during peacetime.

During wartime, the leader receives expanded authority.

The leader may skip votes during peacetime, but doing so causes opinion penalties.

Leadership lasts indefinitely unless the leader dies or is removed.

Popular opinion matters when determining who should lead. Rengo power alone does not determine leadership.

12.4 Treasury and Offices
The Rengo has a shared treasury funded by a percentage of member-house income.

The council determines the contribution percentage.

The Rengo may establish internal offices, including a treasurer.

12.5 Leaving the Rengo
A member house may request to leave.

The request is decided through a vote.

If approved, the house may leave after paying tribute.

If rejected, leaving anyway causes severe relationship penalties and a risk of conflict.

The cost of departure depends on the member house's power and finances.

12.6 Formalization
A powerful member family may propose formalizing the Rengo.

A family with more than 50% of total Rengo power may propose formalization.

At 80% or more, formalization may be forced.

The Rengo's power distribution is not the sole determinant of leadership or political influence.

13. Financial and Organizational Management
The organization manages its own finances and internal economic activity.

The initial prototype begins with extortion and protection rackets as its primary income source.

Future systems may introduce additional criminal operations, businesses, tribute, expenses, salaries and organizational investments.

Advisory special ranks provide organizational bonuses through their expertise.

External professionals such as accountants and lawyers may eventually be retained, with the Kaikei and Shingiin improving their effectiveness.

14. Technical Architecture
The current implementation uses:

Godot 4.7.2.
C++ GDExtension.
godot-cpp 10.0.0.
GDScript for UI.
C++ for simulation logic.
JSON for initial scenario and configuration data.
14.1 Current Systems
The current C++ simulation includes:

SimulationCore

Main simulation coordinator.
Owns and coordinates the simulation systems.
Exposes simulation functionality to GDScript.
TimeSystem

Manages simulation time.
Advances the simulation by month.
ScenarioLoader

Loads scenario data from JSON.
OrganizationManager

Creates and manages organizations.
Handles organizational relationships and hierarchy.
CharacterManager

Creates and manages character records.
MembershipManager

Creates and manages character memberships.
Tracks membership rank, lineage and Associate status.
Supports Associate verification and initiation.
Supports linear rank promotion.
Handles the brother-cup transition from child to brother lineage.
Supports direct appointment to lineage-eligible special ranks.
The current membership lifecycle functions have been exposed through SimulationCore and tested from GDScript. The current special-rank appointment logic checks lineage eligibility, but does not yet enforce post vacancies or appointment authority.

14.2 Architectural Direction
Systems should remain independent where possible.

Character identity should not be tightly coupled to organizational membership.

Membership and rank logic should remain separate from character identity.

Organizational structure should not be confused with operational crew assignments.

The rank system should support linear ranks, lineage-dependent special ranks, direct appointments and rank-specific permissions.

The architecture should allow new organization types, ranks, appointments, scenarios and mechanics to be introduced without rewriting unrelated systems.

15. Development Priorities
The immediate priority is to build a functional local prototype.

Development should proceed incrementally.

The current foundations include:

Simulation time.
Scenario loading.
Organization creation and hierarchy.
Character creation.
Membership creation and lifecycle transitions.
Further work should establish house leadership, crews, HQ command, command capacity, recruitment and organizational management.

Larger systems such as extensive territorial simulation, advanced criminal operations, Rengo politics and large-scale world simulation can be expanded as the prototype matures.

16. Design Status
This document describes the current intended design.

Some mechanics, formulas, balance values and implementation details remain provisional.

The architecture should preserve the ability to revise these rules without major restructuring.

The immediate goal is not to simulate every aspect of Japanese society or every criminal organization in the country.

The goal is to build a compelling simulation of a criminal organization, its hierarchy, its members and the stories that emerge from managing them.
