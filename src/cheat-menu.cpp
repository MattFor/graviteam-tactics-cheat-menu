// Cheat Menu: a page of cheats for the unit the player has, or for his whole side.
#include "gtmod.h"

#include <windows.h>

#include <cstdio>
#include <iterator>

namespace
{
	const gtm_api* gt;

	struct
	{
		float menu    = VK_DELETE;
		float side    = 0; // 0: the unit the player has, 1: every unit of his side
		float protect = 0, supply = 0, reload = 0;
	} set;

	void* safe; // the unit that is protected now
	bool  side_safe;

	// The unit the player drives, or the one he has selected. A soldier in a vehicle stands for the vehicle.
	void* mine()
	{
		void* unit = gt->vehicle_taken();
		unit       = unit ? unit : gt->soldier_taken();
		unit       = unit ? unit : gt->selected();
		void* ride = gt->vehicle_of( unit );
		unit       = ride ? ride : unit;
		return unit && gt->unit_is_players( unit ) ? unit : nullptr;
	}

	// Runs what for the unit of the player or for all units of his side. Returns how many.
	int each( void ( *what )( void* unit ) )
	{
		if ( set.side == 0 )
		{
			void* unit = mine();
			if ( unit )
			{
				what( unit );
			}
			return unit != nullptr;
		}
		static void* units[4096];
		int          done = 0;
		for ( const char* cls : { "i_techn", "i_human" } )
		{
			int count = gt->units( cls, units, ( int )std::size( units ) );
			for ( int i = 0; i < count && i < ( int )std::size( units ); ++i )
			{
				if ( gt->unit_is_players( units[i] ) )
				{
					what( units[i] );
					++done;
				}
			}
		}
		return done;
	}

	void refill( void* unit )
	{
		gt->unit_refill( unit );
	}

	void repair( void* unit )
	{
		gt->unit_repair( unit );
	}

	void reload( void* unit )
	{
		gt->vehicle_reload( unit );
	}

	void protect()
	{
		bool  all  = set.protect != 0 && set.side != 0;
		void* unit = set.protect != 0 && set.side == 0 ? mine() : nullptr;
		if ( all != side_safe )
		{
			gt->unit_protect( nullptr, all );
			side_safe = all;
		}
		if ( safe && unit != safe )
		{
			gt->unit_protect( safe, 0 );
		}
		if ( unit )
		{
			gt->unit_protect( unit, 1 ); // each frame: a unit of the next battle can have the same address
		}
		safe = unit;
	}

	// Runs once a frame in a battle.
	void frame( void*, void*, void* )
	{
		if ( gt->key_pressed( ( int )set.menu ) && gt->in_battle() && !gt->key_down( VK_CONTROL ) )
		{
			gt->menu_show( "Cheats" );
		}
		protect();
		if ( set.reload != 0 )
		{
			each( reload );
		}
		if ( set.supply != 0 )
		{
			each( refill );
		}
	}

	const char* const who[] = { "the unit in use", "the whole side", nullptr };

	// The cheats have no key in the settings file: a new start of the game is a game without cheats.
	gtm_option page[] = {
		{ GTM_CHOICE, nullptr, nullptr, "Cheats work for", &set.side, 0, 0, 0, who },
		{ GTM_TOGGLE, nullptr, nullptr, "No damage", &set.protect, 0, 0, 0, nullptr },
		{ GTM_TOGGLE, nullptr, nullptr, "Endless ammunition and fuel", &set.supply, 0, 0, 0, nullptr },
		{ GTM_TOGGLE, nullptr, nullptr, "Load at once", &set.reload, 0, 0, 0, nullptr },
		{ GTM_ACTION, nullptr, "repair", "Repair and heal now", nullptr, 0, 0, 0, nullptr },
		{ GTM_ACTION, nullptr, "refill", "Fill up ammunition and fuel now", nullptr, 0, 0, 0, nullptr },
		{ GTM_KEY, "keys", "menu", "Open this page", &set.menu, 0, 0, 0, nullptr },
	};

	void changed( int index, void* )
	{
		if ( page[index].kind == GTM_ACTION )
		{
			each( page[index].key[2] == 'p' ? repair : refill );
		}
	}

	void command( const char* args, char* reply, size_t size, void* )
	{
		char  name[16] = "";
		float value    = 1;
		sscanf( args, "%15s %f", name, &value );
		const struct
		{
			const char* name;
			float*      value;
		} toggles[] = { { "side", &set.side }, { "protect", &set.protect }, { "supply", &set.supply }, { "reload", &set.reload } };
		for ( auto& toggle : toggles )
		{
			if ( !lstrcmpA( name, toggle.name ) )
			{
				*toggle.value = value != 0;
				snprintf( reply, size, "ok" );
				return;
			}
		}
		bool fix = !lstrcmpA( name, "repair" );
		if ( fix || !lstrcmpA( name, "refill" ) )
		{
			int units = each( fix ? repair : refill );
			snprintf( reply, size, units ? "ok: %d" : "error: select or take a unit of your side first", units );
			return;
		}
		snprintf( reply, size, "side %g protect %g supply %g reload %g", ( double )set.side, ( double )set.protect, ( double )set.supply, ( double )set.reload );
	}
} // namespace

int gtm_mod_init( const gtm_api* api )
{
	if ( api->version < 3 )
	{
		api->log( "cheat-menu: this mod needs the modkit 1.2.0 or later" );
		return 1;
	}
	gt = api;
	gt->menu( "Cheats", page, ( int )std::size( page ), changed, nullptr );
	gt->on_message( "i_gamecam", "gamecam", "tick", GTM_AFTER, frame, nullptr );
	gt->add_command( "cheat", "[side|protect|supply|reload 0|1] | repair | refill: cheats for the unit in use or the whole side", command, nullptr );
	return 0;
}
