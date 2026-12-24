#ifndef ATC_H
#define ATC_H

#include <boost/typeof/typeof.hpp>

#define PAUSE(ms) boost::thread::sleep(boost::get_system_time() + boost::posix_time::milliseconds(ms))

#define FOREACH(list,item) for(BOOST_TYPEOF(list)::iterator item = list.begin(); item != list.end(); item++)
#define FOREACHR(list,item) for(BOOST_TYPEOF(list)::reverse_iterator item = list.rbegin(); item != list.rend(); item++)

#endif
