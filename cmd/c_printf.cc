/*                            -*- C++ -*-
 * Copyright (C) 2020-2026 Felix Salfelder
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
 * printf command, similar to the usual one.
 */
#include "globals.h"
#include "m_expression.h"
#include "m_base_vams.h"
#include "c_comand.h"
#include "e_cardlist.h"
#include "l_string.h"
/*--------------------------------------------------------------------------*/
namespace {
/*--------------------------------------------------------------------------*/
class CMD_PRINTF : public CMD {
public:
  CMD_PRINTF() : CMD() {}
private:
  CMD_PRINTF(CMD_PRINTF const& p) : CMD(p) {}
  CMD* clone()const override {return new CMD_PRINTF(*this);}
public:
  void do_it(CS& cmd, CARD_LIST* Scope)override {
    assert(Scope);
    char s1[2048];
    char* oseek=s1;
//    std::string s;
    trace1("printf::do_it", cmd.tail());
    Quoted_String s;
    cmd >> s;
    if(!cmd){
      throw Exception_CS("need string\n", cmd);
    }else{
      assert(s.c_str());
    }
    OMSTREAM _out = IO::mstdout;
    _out.reset();
    // .String::operator std::string());
    Quoted_String s__(s);
    char* s0 = strdup(s__.c_str());
    char* iseek = s0;
    char* percend = strchrnul(iseek, '%');
    strncpy(s1, s0, unsigned(percend-iseek));
    oseek+= percend-iseek;
    iseek = percend;

    while(cmd.more()){
      cmd >> ',';
      char c = cmd.peek();
      trace1("peek", c);
      if (c == '>') {
	outset(cmd, &_out);
	break;
      }else if (cmd >> '\\') { untested();
	*oseek = cmd.ctoc();
	if(*oseek == 'n'){ untested();
	  *oseek = '\n';
	}else{ untested();
	}
	++oseek;
      }else{
      }
      Expression e(cmd);
      Expression r(e, Scope->params());
      double d=0.;
      try{
	d = r.eval();
      } catch (Exception const& err) { untested();
	incomplete();
	throw err;
      }

      percend = strchrnul(percend+1, '%');
      *percend = 0;
      oseek += sprintf(oseek, iseek, d );
      *percend = '%';
      iseek = percend;
    }
    *oseek = 0;
    cmd.check(bDANGER, "syntax error parsing expression");
    trace1("done", s1);
    _out << std::string(s1);
    _out.reset();
    free(s0);
  }
} p0;
DISPATCHER<CMD>::INSTALL d0(&command_dispatcher, ".printf|`printf", &p0);
/*--------------------------------------------------------------------------*/
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
