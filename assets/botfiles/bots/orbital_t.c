/*
===========================================================================
Copyright (C) 2026 Pew Pew Productions

Original bot chat for the clean-room OrbitaL player model in
ReQoning Wave Arena. The shared teamplay chat is included from
teamplay.h (OpenArena / Quake III bot files, GNU GPL v2).

ReQoning Wave Arena is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.
===========================================================================
*/


chat "OrbitaL"
{
	#include "teamplay.h"

	type "game_enter"
	{
		"Both of my eyes are open. Neither of them blinks.";
		"I see every one of you. Twice.";
		"Something just split in the dark. It was me.";
		"Don't look into the iris, ", 1, ". It looks back.";
	}

	type "game_exit"
	{
		"The eye closes. It is still watching.";
		"I will remember your outline, ", 1, ".";
		"Going dormant. Not blind.";
	}

	type "level_start"
	{
		"Two pupils. Zero blind spots.";
		4, " has so many corners. I can see around all of them.";
		"Splitting my focus. One half for you, one half for the rest.";
		"Stay where I can see you. That is everywhere.";
	}

	type "level_end"
	{
		"The iris narrows. The hunt pauses.";
		"I counted every frag. Both eyes agree.";
		"Rest your eyes, ", 1, ". I won't.";
	}

	type "level_end_victory"
	{
		"BoOmShAcKaLaCkA!";
		"Two eyes, one winner.";
		"I watched you lose from every angle.";
		"Divided, and still whole. And still on top.";
	}

	type "level_end_lose"
	{
		"One of my eyes saw that coming. The other is disappointed.";
		"Next time I will watch you more closely.";
		"A blink. That is all it took.";
	}

	type "hit_talking"
	{
		"I was speaking. My eyes were not.";
		"Shoot me while I talk, ", 0, ". I still see you.";
		"Rude. Both pupils noticed.";
	}

	type "hit_nodeath"
	{
		"You grazed one eye. The other one is angry.";
		"I felt that. I also saw where you are going.";
		"Still standing. Still staring.";
	}

	type "hit_nokill"
	{
		"You are still moving. Not for long.";
		"A glancing look, ", 0, ".";
		"Hold still. I am focusing.";
	}

	type "death_telefrag"
	{
		"You arrived inside my view.";
		"Even I did not see that coming. Almost.";
		"Occupied space. Noted.";
	}

	type "death_cratered"
	{
		"The floor came up faster than I tracked it.";
		"Both eyes watched the ground. Neither helped.";
		"Gravity wins one.";
	}

	type "death_lava"
	{
		"Too bright. Even for me.";
		"My iris is boiling.";
		"Hot. Very hot.";
	}

	type "death_slime"
	{
		"Something is clouding my lens.";
		"The slime sees me now.";
		"Murky. I hate murky.";
	}

	type "death_drown"
	{
		"Water over the eye.";
		"I could see the surface. I could not reach it.";
		"Blurred.";
	}

	type "death_suicide"
	{
		"I looked the wrong way.";
		"A rare blink.";
		"That one was my own fault.";
	}

	type "death_gauntlet"
	{
		"Too close. You got between my eyes.";
		"Up close, ", 0, "? Bold.";
		"You touched the iris.";
	}

	type "death_rail"
	{
		"I saw the beam. I did not move.";
		"Clean line, ", 0, ". I respect the aim.";
		"One shot through my stare.";
	}

	type "death_bfg"
	{
		"Too much light.";
		"That filled both of my eyes.";
		"Subtle, ", 0, ".";
	}

	type "death_insult"
	{
		"Lucky angle, ", 0, ".";
		"You caught me mid-split.";
		"Enjoy it. I am already watching you again.";
	}

	type "death_praise"
	{
		".indeed";
		"Good shot, ", 0, ". I saw it coming and still fell.";
		"Well tracked.";
	}

	type "kill_rail"
	{
		"BoOmShAcKaLaCkA!";
		"Pew pew!";
		"One line. Two eyes. No miss.";
		"I saw you through the wall of your own confidence, ", 0, ".";
	}

	type "kill_gauntlet"
	{
		"BoOmShAcKaLaCkA!";
		"Close enough to see both pupils, ", 0, "?";
		"Pew pew, ", 0, ".";
		"Right up against the iris. Bad idea.";
	}

	type "kill_telefrag"
	{
		"BoOmShAcKaLaCkA!";
		"Pew pew!";
		"You spawned into my stare.";
		"Same space. My space.";
	}

	type "kill_suicide"
	{
		"You saved me the trouble, ", 0, ".";
		"I was watching. I did nothing. You did it yourself.";
		"Pew pew, anyway.";
	}

	type "kill_insult"
	{
		"Pew pew!";
		"Pew pew, ", 0, ".";
		"Two pupils, zero blind spots.";
		"You were seeing double. I was not.";
		"I split my focus and still found you.";
	}

	type "kill_praise"
	{
		".indeed";
		"You made me use both eyes, ", 0, ".";
		"Good fight. I will remember how you moved.";
	}

	type "random_insult"
	{
		"I can see your next strafe, ", 0, ".";
		"Stop hiding. There is nowhere I am not looking.";
		"Your aim wanders. My eyes do not.";
	}

	type "random_misc"
	{
		".indeed";
		"Do you ever feel watched?";
		"The iris turns. Slowly.";
		"Some cells divide. Some just watch.";
	}
}
