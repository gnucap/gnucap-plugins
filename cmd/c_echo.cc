/*                                    -*- C++ -*-
 * Copyright (C) 2026 Felix Salfelder
 *
 * This file is part of "Gnucap", the Gnu Circuit Analysis Package
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
 * 02110-1301, USA.
 *------------------------------------------------------------------
 * echo command
 */
#include "globals.h"
#include "c_comand.h"
/*--------------------------------------------------------------------------*/
namespace {
/*--------------------------------------------------------------------------*/
class CMD_ECHO : public CMD {
public:
  void do_it(CS& cmd, CARD_LIST*)override {
    std::string what=cmd.tail();
    std::string str;
    OMSTREAM out = IO::mstdout;
    out.reset();
    while(cmd.ns_more()){
      if(cmd.match1('>')){
	outset(cmd, &out);
	break;
      }else if(cmd.match1('\n')){ untested();
	break;
      }
      str += cmd.ctoc();
    }
    out << str << '\n';
    out.reset();
    fflush(stdout); //hack. needed?
  }
} p6;
DISPATCHER<CMD>::INSTALL d6(&command_dispatcher, "`echo|.echo", &p6);
/*--------------------------------------------------------------------------*/
} // namespace
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
