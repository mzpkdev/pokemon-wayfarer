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
@ Every TV opens with POKéMON NEWS (.product/specs/daily-swarms.md#tv-news): today's swarms, the
@ player's region first, then each region's sale or service day when one is on or coming up. One
@ programme follows on each map visit, in any region.
EventScript_PokemonNews::
	msgbox PokemonNews_Text_Greeting, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, WildSwarms_BufferNextReport
	goto_if_eq VAR_RESULT, FALSE, EventScript_PokemonNewsNoSwarms
EventScript_PokemonNewsSwarm:
	msgbox PokemonNews_Text_Swarm, MSGBOX_DEFAULT
	specialvar VAR_RESULT, WildSwarms_BufferNextReport
	goto_if_eq VAR_RESULT, TRUE, EventScript_PokemonNewsSwarm
	goto EventScript_PokemonNewsEvents

EventScript_PokemonNewsNoSwarms:
	msgbox PokemonNews_Text_NoSwarms, MSGBOX_DEFAULT
EventScript_PokemonNewsEvents:
	setvar VAR_0x8004, 0
EventScript_PokemonNewsNextEvent:
	specialvar VAR_RESULT, NewsEvents_BufferNextReport
	goto_if_eq VAR_RESULT, FALSE, EventScript_PokemonNewsEnd
	msgbox PokemonNews_Text_LatestFrom, MSGBOX_DEFAULT
	special NewsEvents_ShowReport
	waitmessage
	waitbuttonpress
	goto EventScript_PokemonNewsNextEvent
EventScript_PokemonNewsEnd:
	return

EventScript_TurnOffWatchedTV::
	special TurnOffTVScreen
	releaseall
	end

PokemonNews_Text_Greeting:
	.string "It's time for POKéMON NEWS!$"

PokemonNews_Text_Swarm:
	.string "{STR_VAR_1}, {STR_VAR_3}:\n"
	.string "{STR_VAR_2} are swarming today!$"

PokemonNews_Text_NoSwarms:
	.string "No swarms have been reported today.\n"
	.string "Check in again tomorrow!$"

PokemonNews_Text_LatestFrom:
	.string "And now, the latest from\n"
	.string "{STR_VAR_3}.$"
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
