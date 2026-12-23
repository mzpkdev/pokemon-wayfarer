EventScript_TV::
	lockall
	incrementgamestat GAME_STAT_WATCHED_TV
	special ResetTVShowState
	specialvar VAR_RESULT, CheckForPlayersHouseNews
	goto_if_eq VAR_RESULT, PLAYERS_HOUSE_TV_MOVIE, EventScript_PlayersHouseMovie
	goto_if_eq VAR_RESULT, PLAYERS_HOUSE_TV_LATI, EventScript_PlayersHouseLatiNewsFlash
#if IS_WAYFARER
	call EventScript_PokemonNews
	specialvar VAR_RESULT, IsTVProgrammeNext
	goto_if_eq VAR_RESULT, FALSE, EventScript_TurnOffWatchedTV
	specialvar VAR_RESULT, IsGabbyAndTyShowOnTheAir
	goto_if_eq VAR_RESULT, TRUE, EventScript_DoInSearchOfTrainers
	goto EventScript_TryDoTVShow
#else
	goto_if_unset FLAG_SYS_TV_START, EventScript_MomDadMightLikeThis1
	goto_if_set FLAG_SYS_TV_WATCH, EventScript_MomDadMightLikeThis1
	specialvar VAR_RESULT, IsGabbyAndTyShowOnTheAir
	goto_if_eq VAR_RESULT, TRUE, EventScript_DoInSearchOfTrainers
	goto EventScript_TryDoPokeNews
#endif
	end

#if IS_WAYFARER
@ Every TV opens with POKéMON NEWS (.product/specs/televisions.md): today's swarm in the
@ TV's region, then the region's sale or service day when one is on or coming up. One
@ programme follows on each map visit, in any region.
EventScript_PokemonNews::
	msgbox PokemonNews_Text_Greeting, MSGBOX_DEFAULT
	specialvar VAR_RESULT, WildSwarms_BufferReport
	goto_if_eq VAR_RESULT, FALSE, EventScript_PokemonNewsNoSwarm
	msgbox PokemonNews_Text_Swarm, MSGBOX_DEFAULT
	goto EventScript_PokemonNewsEvent
EventScript_PokemonNewsNoSwarm:
	msgbox PokemonNews_Text_NoSwarm, MSGBOX_DEFAULT
EventScript_PokemonNewsEvent:
	specialvar VAR_RESULT, NewsEvents_BufferReport
	goto_if_eq VAR_RESULT, FALSE, EventScript_PokemonNewsNoEvent
	msgbox PokemonNews_Text_InOtherNews, MSGBOX_DEFAULT
	special NewsEvents_ShowReport
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, TvWorldNews_BufferStory
	goto EventScript_PokemonNewsStory
@ One world story about the TV's region, or the player's own new badge or League win
@ (.product/specs/tv-world-news.md). "In other news…" opens it when no event came first.
EventScript_PokemonNewsNoEvent:
	specialvar VAR_RESULT, TvWorldNews_BufferStory
	goto_if_eq VAR_RESULT, TV_STORY_NONE, EventScript_PokemonNewsEnd
	msgbox PokemonNews_Text_InOtherNews, MSGBOX_DEFAULT
EventScript_PokemonNewsStory:
	switch VAR_RESULT
	case TV_STORY_TRAINER, EventScript_PokemonNewsTrainer
	case TV_STORY_LEGENDARY, EventScript_PokemonNewsLegendary
	case TV_STORY_HARBOR_DAY, EventScript_PokemonNewsHarborDay
	case TV_STORY_HARBOR_NIGHT, EventScript_PokemonNewsHarborNight
	case TV_STORY_BADGE, EventScript_PokemonNewsBadge
	case TV_STORY_LEAGUE, EventScript_PokemonNewsLeague
EventScript_PokemonNewsEnd:
	return
EventScript_PokemonNewsTrainer:
	msgbox PokemonNews_Text_TrainerSighting, MSGBOX_DEFAULT
	return
EventScript_PokemonNewsLegendary:
	msgbox PokemonNews_Text_LegendaryStirring, MSGBOX_DEFAULT
	return
EventScript_PokemonNewsHarborDay:
	msgbox PokemonNews_Text_HarborDay, MSGBOX_DEFAULT
	return
EventScript_PokemonNewsHarborNight:
	msgbox PokemonNews_Text_HarborNight, MSGBOX_DEFAULT
	return
EventScript_PokemonNewsBadge:
	msgbox PokemonNews_Text_RisingBadge, MSGBOX_DEFAULT
	return
EventScript_PokemonNewsLeague:
	msgbox PokemonNews_Text_RisingLeague, MSGBOX_DEFAULT
	return

EventScript_TurnOffWatchedTV::
	special TurnOffTVScreen
	releaseall
	end

PokemonNews_Text_Greeting:
	.string "It's time for POKéMON NEWS!$"

PokemonNews_Text_Swarm:
	.string "{STR_VAR_1}:\n"
	.string "{STR_VAR_2} are swarming today!$"

PokemonNews_Text_NoSwarm:
	.string "No swarms have been reported today.\n"
	.string "Check in again tomorrow!$"

PokemonNews_Text_InOtherNews:
	.string "In other news…$"

PokemonNews_Text_TrainerSighting:
	.string "Trainer sightings! {STR_VAR_1}\n"
	.string "has been spotted at\p"
	.string "{STR_VAR_2} today.$"

PokemonNews_Text_LegendaryStirring:
	.string "Hikers report a strange cry\n"
	.string "echoing from {STR_VAR_1}…$"

PokemonNews_Text_HarborDay:
	.string "Harbor report! The {STR_VAR_1}\n"
	.string "calls at {STR_VAR_2} today,\p"
	.string "bound for {STR_VAR_3}.$"

PokemonNews_Text_HarborNight:
	.string "Harbor report! The {STR_VAR_1}\n"
	.string "calls at {STR_VAR_2} tonight,\p"
	.string "bound for {STR_VAR_3}.$"

PokemonNews_Text_RisingBadge:
	.string "Big news from {STR_VAR_1}!\n"
	.string "A young trainer named {PLAYER}\p"
	.string "has won the {STR_VAR_2}!$"

PokemonNews_Text_RisingLeague:
	.string "Big news from the {STR_VAR_1}!\n"
	.string "A young trainer named {PLAYER}\p"
	.string "has won it all!$"
#endif

EventScript_TryDoTVShow::
	specialvar VAR_0x8004, GetRandomActiveShowIdx
	goto_if_eq VAR_0x8004, 255, EventScript_MomDadMightLikeThis2
	specialvar VAR_RESULT, GetNextActiveShowIfMassOutbreak
	goto_if_eq VAR_RESULT, 255, EventScript_MomDadMightLikeThis2
	copyvar VAR_0x8004, VAR_RESULT
	specialvar VAR_RESULT, GetSelectedTVShow
	goto_if_ne VAR_RESULT, 0, EventScript_DoTVShow
	end

EventScript_MomDadMightLikeThis1::
	special GetMomOrDadStringForTVMessage
	msgbox gText_MomOrDadMightLikeThisProgram, MSGBOX_DEFAULT
	special TurnOffTVScreen
	releaseall
	end

EventScript_PlayersHouseMovie::
	msgbox PlayersHouse_1F_Text_TheresAMovieOnTV, MSGBOX_DEFAULT
	releaseall
	end

@ special InitRoamer is a junk call. Its input var (VAR_0x8004) hasn't been set, and
@ It's called again when Mom actually asks for the color, overwriting
@ whatever it does here.
EventScript_PlayersHouseLatiNewsFlash::
	msgbox PlayersHouse_1F_Text_LatiEmergencyNewsFlash, MSGBOX_DEFAULT
#if !IS_WAYFARER
	special InitRoamer
#endif
	clearflag FLAG_SYS_TV_LATIAS_LATIOS
	setflag FLAG_LATIOS_OR_LATIAS_ROAMING
	special TurnOffTVScreen
	releaseall
	end

@ The following is a loop for the TV show messages
@ VAR_RESULT is set to TRUE when the show has printed its final message
EventScript_DoTVShow::
	special DoTVShow
	waitmessage
	waitbuttonpress
	goto_if_ne VAR_RESULT, TRUE, EventScript_DoTVShow
	goto EventScript_TurnOffTV
	end

EventScript_TurnOffTV::
	special TurnOffTVScreen
#if IS_WAYFARER
	@ A setflag here would be another region's flag outside HOENN.
	special SetTVProgrammeWatched
#else
	setflag FLAG_SYS_TV_WATCH
#endif
	releaseall
	end

EventScript_MomDadMightLikeThis2::
#if IS_WAYFARER
	goto EventScript_TurnOffTV
#endif
	special GetMomOrDadStringForTVMessage
	msgbox gText_MomOrDadMightLikeThisProgram, MSGBOX_DEFAULT
	goto EventScript_TurnOffTV
	end

EventScript_TryDoPokeNews::
	special DoPokeNews
	goto_if_eq VAR_RESULT, FALSE, EventScript_TryDoTVShow
	waitmessage
	waitbuttonpress
	goto EventScript_TurnOffTV
	end

EventScript_DoInSearchOfTrainers::
	special DoTVShowInSearchOfTrainers
	waitmessage
	waitbuttonpress
	goto_if_eq VAR_RESULT, 0, EventScript_DoInSearchOfTrainers
	goto EventScript_TurnOffTV
	end
