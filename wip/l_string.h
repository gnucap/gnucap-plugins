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
 * string from mg_pp
 */
#include <m_base.h>
/*--------------------------------------------------------------------------*/
inline void append_to(CS& f, std::string& to, std::string until)
{
//  trace2("append_to", f.tail().substr(0,10), f.ns_more());
  if(!f.ns_more()) { untested();
    try{ untested();
      f.getline("");
      to+="\n";
//      trace2("got line", f.tail().substr(0,10), f.ns_more());
    }catch (Exception_End_Of_Input const&) { untested();
      assert(!f.ns_more());
    }
  }else{
  }

  // while (f.peek() && (!isgraph(f.peek()))) { untested();
  //   to += f.ctoc();
  // }

  while (f.ns_more()) {
    trace1("match1?", until);
    std::string chunk = f.get_to(until);
    to += chunk;
    if(f.match1(until)){
      // match
      return;
    }else{ untested();
      trace3("no match", until, chunk, f.tail().substr(0,30));
      try{ untested();
	f.getline("");
	to += "\n";
	trace2("got line2 ", f.tail().substr(0,10), f.ns_more());
      }catch( Exception_End_Of_Input const& x){ untested();
//	to += "\n"; // BUG? BUG1
	trace2("EOI", to.substr(0,20), chunk);
      }
    }
  }

}
/*--------------------------------------------------------------------------*/
class Quoted_String : public String {
public:
  void parse(CS& f) override {
    trace1("qs parse0", f.tail());
    if(f.skip1('\"')) {
      trace1("qs parse1", f.tail());
      parse_(f);
    }else{ untested();
    }
  }
  std::string val_string()const override	{ untested();
    if(_data){ untested();
      // BUG: missing escape?
      return '"' + std::string(_data) + '"';
    }else{ untested();
      unreachable();
      return "nul"; // uh. make sure to query is_NA;
    }
  }
  char const* c_str()const { return _data; }

private:
  void parse_(CS& f) {
    std::string data; // = "\"";
    trace1("qs parse", f.tail());
    while(true) {
      while (f.peek() && (!isgraph(f.peek()))) {
	trace1("qs a0", f.peek());
	data += f.ctoc();
      }
      trace2("qs a1", data, f.peek());

      append_to(f, data, "\\\"\n");
      trace2("qs a2", data, f.peek());
      if (f.skip1('"')) {
	break;
//       }else if (f.peek() == '\n') { untested();
// 	data += '\\';
// 	data += f.ctoc();
      }else if (f.skip1('\\')) {
	if(f.skip1('n')){
	  data += '\n';
	}else if(f.skip1('\\')){ untested();
	  data += '\\';
	}else{
	  incomplete();
	}
      }else{ untested();
	trace2("qs", data, f.peek());
	throw Exception_CS("need '\"'", f);
      }
    }
    // data += "\n";
    trace1("Quoted_String", data);
    String::operator=(data);
  }
  void dump(std::ostream& o)const override;
};
/*--------------------------------------------------------------------------*/
inline void Quoted_String::dump(std::ostream& o) const
{ untested();
  assert(_data);
  for(char* c=_data; c; ++c) { untested();
    if(*c=='\n'){ untested();
      o << '\\';
    }else{ untested();
    }
    o << *c;
  }
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet
