// File: pf/helpers/Offset.cpp


/*
Copyright (C) 2026 renfald <https://github.com/renfald>

This file is part of gw2formats.

gw2formats is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <gw2formats/pf/helpers/Offset.h>

namespace gw2f {
	namespace pf {
		namespace helpers {

			namespace {

				thread_local size_t s_offsetSize = sizeof( int32 );

			}; // anon namespace

			size_t offsetSize( ) {
				return s_offsetSize;
			}

			OffsetSizeScope::OffsetSizeScope( size_t p_size )
				: m_previous( s_offsetSize ) {
				s_offsetSize = p_size;
			}

			OffsetSizeScope::~OffsetSizeScope( ) {
				s_offsetSize = m_previous;
			}

		}; // namespace helpers
	}; // namespace pf
}; // namespace gw2f
