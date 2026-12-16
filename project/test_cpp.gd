extends Node


# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var simulation=SimulationCore.new()
	
	print(simulation.get_status_message(),"\n")
	
	var loaded=simulation.load_scenario("res://data/scenarios/reconstruction_1946.json")
	
	if not loaded:
		print("Failed to load scenario!")
		return
	print("Scenario loaded succesfully!","\n")
	
	print("Current date: ",simulation.get_current_month(),"/",simulation.get_current_year())
	print("Current turn: ",simulation.get_turn_number())
	
	simulation.advance_month()
	
	print("After advancing: ",simulation.get_current_month(),"/",simulation.get_current_year())
	print("Current turn:",simulation.get_turn_number(),"\n")
	
	print("\n\n\n\n ORGANIZATION TESTING\n")
	
	var created=simulation.create_organization("org001","Yakuza-gumi","YAKUZA", "BOSS_HOUSE","")
	print("Organization created: ",created)
	
	var duplicate=simulation.create_organization("org001","Yakuza-gang-gumi","YAKUZA","BOSS_HOUSE","")
	print("Organization created: ",duplicate)
	
	var vassal_house=simulation.create_organization("org002","Dragon-kai","YAKUZA","VASSAL_HOUSE","org001")
	var vassal_crew=simulation.create_organization("org003","Tiger-ikka","YAKUZA","VASSAL_CREW","org002")
	var vassal_crew2=simulation.create_organization("org004","Elephant-gumi","YAKUZA","BOSS_HOUSE","")
	var vassal_crew3=simulation.create_organization("org005","Inu-gumi","YAKUZA","VASSAL_CREW","org002")
	var vassal_crew4=simulation.create_organization("org006","Neko-kai","YAKUZA","VASSAL_CREW","org002")
	
	
	print("Organization count: ",simulation.get_organization_count(),"\n")
	
	print("Organization name: ",simulation.get_organization_name("org003"))
	print("Non-existent Organization: ",simulation.get_organization_name("org999"),"\n")
	
	print("Yakuza-gumi parent:",simulation.get_parent_organization_id("org001"))
	print("Dragon-kai parent:",simulation.get_parent_organization_id("org002"))
	print("Tiger-ikka parent:",simulation.get_parent_organization_id("org003"),"\n")

	print("Yakuza-gumi Subsidiaries: ",simulation.get_direct_subsidiaries("org001"))
	print("Dragon-kai Subsidiaries: ",simulation.get_direct_subsidiaries("org002"))
	print("Neko-kai Subsidiaries: ",simulation.get_direct_subsidiaries("org006"),"\n")

	print("Dragon-kai ultimate boss: ", simulation.get_ultimate_boss_house_id("org001"))
	print("Neko-kai ultimate boss: ", simulation.get_ultimate_boss_house_id("org006"))
	print("Yakuza-gumi ultimate boss: ",simulation.get_ultimate_boss_house_id("org001"))
	print("Non-Existents ultimate boss: ", simulation.get_ultimate_boss_house_id("org999"),"\n")

	print("Yakuza-gumi all descendants list: ",simulation.get_all_descendants("org001"))
	print("Elephant-gumi all descendants list: ",simulation.get_all_descendants("org004"),"\n")

	print("Neko-Kai ancestors list: ",simulation.get_ancestors("org006"))
	print("Yakuza-gumi ancestors list: ",simulation.get_ancestors("org001"),"\n")
	
	print("Changing allegiance of Elephant-gumi: ",simulation.submit_to_house("org004","org001"))
	print("Giving Elephant-gumi to Dragon-kai: ",simulation.transfer_allegiance("org004","org002"))
	print("Dragon-Kai Declares independence from Yakuza-gumi: ",simulation.declare_independence("org002"))
	print("Checking ancestors of Elephant-gumi",simulation.get_ancestors("org004"),"\n")

	print("\n\n\n\n CHARACTER TESTING\n")
	
	var character_created=simulation.create_character(
		"char001",
		"Sato",
		"Takeshi",
		5,
		1920,
		"namba")
	
	print("Character created: ", character_created)
	print("Character count: ", simulation.get_character_count())
	print("Character name: ", simulation.get_character_name("char001"))
	
	print("\n--- CHARACTER SKILL TESTING ---\n")

	var skill_set = simulation.set_character_skill(
		"char001",
		"INTELLIGENCE",
		70
	)

	print("Skill set: ", skill_set)
	print(
		"Natural intelligence: ",
		simulation.get_character_skill("char001", "INTELLIGENCE")
	)
	
	simulation.create_character(
	"char002",
	"Tanaka",
	"Kenji",
	5,
	1920,
    "namba"
	)

	simulation.recruit_character("char002", "org001")
	
	print("\n\n\n\n MEMBERSHIP TESTING\n")
	
	print("Recruitment successful: ", simulation.recruit_character("char001", "org001"))
	print("Member organization: ", simulation.get_member_organization_id("char001"))
	print("Total memberships: ", simulation.get_membership_count())
	print("Organization members: ", simulation.get_organization_member_count("org001"))
	print("Duplicate recruitment: ", simulation.recruit_character("char001", "org001"))

	print("\n--- MEMBERSHIP LIFECYCLE TESTING ---\n")

# Associate verification
	print(
		"Initiate unproven associate: ",
		simulation.initiate_associate("char001")
	)

	print(
		"Mark associate proven: ",
		simulation.mark_associate_proven(
			"char001",
			simulation.get_current_month(),
			simulation.get_current_year()
			)
		)

	# Initiation
	print(
		"Initiate associate: ",
		simulation.initiate_associate("char001")
	)

	# Linear promotions
	print(
		"Promote to Kanbu: ",
		simulation.promote_linear_rank("char001")
	)

	print(
		"Promote to Senior Kanbu: ",
		simulation.promote_linear_rank("char001")
	)

	# Invalid promotion
	print(
		"Promote beyond Senior Kanbu: ",
		simulation.promote_linear_rank("char001")
	)

	# Brother cup ceremony
	print(
		"Conduct brother cup: ",
		simulation.conduct_brother_cup("char001")
	)

	# Invalid repeated ceremony
	print("Repeat brother cup: ",
		simulation.conduct_brother_cup("char001")
	)

	# Special rank appointment
	print(
		"Appoint Honbucho: ",
		simulation.appoint_special_rank("char001", "HONBUCHO")
	)

	# Invalid lineage appointment
	print(
		"Appoint Fuku-Honbucho: ",
		simulation.appoint_special_rank("char001", "FUKU_HONBUCHO")
	)
	
	print("\n--- LEAVE REQUEST TESTING ---\n")

# Submit a retirement request
	var leave_requested = simulation.request_leave(
	"char001",
	5000,
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Leave request submitted: ", leave_requested)

# Attempt duplicate request (should fail)
	var duplicate_request = simulation.request_leave(
	"char001",
	5000,
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Duplicate leave request: ", duplicate_request)


# Advance to the next month for the boss's decision
	simulation.advance_month()

	print("\n--- LEAVE DECISION TESTING ---\n")

# Boss demands both tribute and yubitsume
	var leave_resolved = simulation.resolve_leave_request(
	"char001",
	"DEMAND_BOTH",
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Leave request resolved: ", leave_resolved)


	print("\n--- YUBITSUME TESTING ---\n")

# Complete the demanded ritual
	var yubitsume_completed = simulation.complete_yubitsume(
	"char001",
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Yubitsume completed: ", yubitsume_completed)

# Attempt to complete the same ritual again (should fail)
	var duplicate_yubitsume = simulation.complete_yubitsume(
	"char001",
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Duplicate yubitsume completion: ", duplicate_yubitsume)
	
	var retirement_finalized = simulation.finalize_retirement(
	"char001",
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Retirement finalized: ", retirement_finalized)
	
	var duplicate_retirement = simulation.finalize_retirement(
	"char001",
	simulation.get_current_month(),
	simulation.get_current_year()
	)

	print("Duplicate retirement: ", duplicate_retirement)
	
	print(
	"Active member joining another organization: ",
	simulation.recruit_character("char001", "org002")
	)
	print(
	"Retired member attempting recruitment: ",
	simulation.recruit_character("char001", "org002")
	)
	
	print("\n--- EXPULSION TESTING ---\n")

	var expelled = simulation.expel_member(
		"char002",
		simulation.get_current_month(),
		simulation.get_current_year()
	)
	print("Member expelled: ", expelled)

	var duplicate_expel = simulation.expel_member(
		"char002",
		simulation.get_current_month(),
		simulation.get_current_year()
	)
	print("Duplicate expulsion: ", duplicate_expel)

	#print("Can expelled member join another organization: ",
	#	simulation.recruit_character("char002", "org002")
	#)
	
	print("\n--- FORMER MEMBER RECRUITMENT TESTING ---\n")

	print(
		"Rejoining expelled organization: ",
		simulation.recruit_former_member("char002", "org001")
	)

	print(
		"Joining a different organization: ",
		simulation.recruit_former_member("char002", "org002")
	)
	
	#print(
	#	"Former member recruited: ",
	#	simulation.recruit_former_member("char002", "org002")
	#)

	#print(
	#	"Former member recruited again: ",
	#	simulation.recruit_former_member("char002", "org001")
	#)
	print("\n--- INITIALIZATION DATE TESTING ---")

	var test_core = SimulationCore.new()

	print("Valid date (1, 1946): ", test_core.intialize(1, 1946))
	print("Current date: ", test_core.get_current_month(), "/", test_core.get_current_year())

	print("Invalid month 0: ", test_core.intialize(0, 1946))
	print("Invalid month 13: ", test_core.intialize(13, 1946))
	print("Invalid year 0: ", test_core.intialize(1, 0))

	print("Date after invalid attempts: ", test_core.get_current_month(), "/", test_core.get_current_year())

	print("Valid date (12, 1946): ", test_core.intialize(12, 1946))
	
	
	print("\n--- RECRUITMENT TESTING ---\n")
	# Create two potential candidates
	simulation.create_character(
		"char003",
		"Suzuki",
		"Akira",
		8,
		1922,
	    "namba"
	)

	simulation.create_character(
		"char004",
		"Yamamoto",
		"Hiroshi",
		3,
		1921,
	    "namba"
	)

	# Issue recruitment order
	var order_created = simulation.issue_recruitment_order(
		"char002",
	    "org002"
	)

	var order_id = simulation.get_recruitment_order_id("char002")

	print("Recruitment order created: ", order_created)
	print("Recruitment order ID: ", order_id)

	# Add candidates
	print(
		"Add candidate 003: ",
		simulation.add_recruitment_candidate(
			"char003",
			order_id,
	        "NEWCOMER"
		)
	)

	print(
		"Add candidate 004: ",
		simulation.add_recruitment_candidate(
			"char004",
			order_id,
	        "NEWCOMER"
		)
	)

	print(
		"Candidates found: ",
		simulation.get_recruitment_candidates(order_id)
	)

	# Complete the order
	print(
		"Complete recruitment order: ",
		simulation.complete_recruitment_order(
			"char002",
			order_id
		)
	)

	# Accept one candidate
	print(
		"Accept candidate 003: ",
		simulation.accept_recruitment_candidate(
			"char002",
			"char003",
			order_id
		)
	)

	# Reject the other
	print(
		"Reject candidate 004: ",
		simulation.reject_recruitment_candidate(
			"char002",
			"char004",
			order_id
		)
	)

	# Verify membership results
	print(
		"Candidate 003 organization: ",
		simulation.get_member_organization_id("char003")
	)

	print(
		"Candidate 004 organization: ",
		simulation.get_member_organization_id("char004"),
		"\n\n\n\n"
	)
	
	print("Setting intelligence: ", simulation.set_character_skill("char001", "INTELLIGENCE", 70))
	print("Assigning analytical: ", simulation.set_character_attribute("char001", "ANALYTICAL", true))

	print("Natural intelligence: ", simulation.get_character_skill("char001", "INTELLIGENCE"))
	print("Has analytical: ", simulation.has_character_attribute("char001", "ANALYTICAL"))
	print("Effective intelligence: ", simulation.get_effective_character_skill("char001", "INTELLIGENCE"))
	print("Assigning ambitious: ", simulation.set_character_personality("char001", "AMBITIOUS", true))
	print("Has ambitious: ", simulation.has_character_personality("char001", "AMBITIOUS"))

	print("Assigning stubborn: ", simulation.set_character_personality("char001", "STUBBORN", true))
	print("Has stubborn: ", simulation.has_character_personality("char001", "STUBBORN"))

	print("Removing ambitious: ", simulation.set_character_personality("char001", "AMBITIOUS", false))
	print("Has ambitious: ", simulation.has_character_personality("char001", "AMBITIOUS"))
	
	print("\nCHARACTER IDENTITY TESTING")

	print("Family name: ", simulation.get_character_family_name("char001"))
	print("Given name: ", simulation.get_character_given_name("char001"))
	print("Birth month: ", simulation.get_character_birth_month("char001"))
	print("Birth year: ", simulation.get_character_birth_year("char001"))
	print("Location: ", simulation.get_character_location_id("char001"))

	print("\nCHARACTER STATUS TESTING")

	print("Yubitsume count: ", simulation.get_character_yubitsume_count("char001"))
	print("Is alive: ", simulation.is_character_alive("char001"))
	print("Has retired: ", simulation.has_character_retired("char001"))
	
	var result = simulation.set_superior_member("char003", "char002")

	print("Superior assigned: ", result)
	print("Char003's superior: ", simulation.get_superior_member("char003"))
	
	print("\n ORGANIZATION LEADER TESTING")

	var leader_set = simulation.set_organization_leader("org002", "char002")
	print("Leader appointed: ", leader_set)

	var leader_id = simulation.get_organization_leader_id("org002")
	print("Organization leader: ", leader_id)
	
	var wrong_org_leader = simulation.set_organization_leader("org002", "char005")
	print("Wrong organization rejected: ", not wrong_org_leader)

	var unknown_org = simulation.set_organization_leader("org999", "char002")
	print("Unknown organization rejected: ", not unknown_org)
	
	
	
	
	
	
	
	
	
	
	
	
	
# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
		pass
