// File: gw2formats/pf/helpers/Offset.h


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

#pragma once

#ifndef GW2FORMATS_PF_HELPERS_OFFSET_H_INCLUDED
#define GW2FORMATS_PF_HELPERS_OFFSET_H_INCLUDED

#include <stdexcept>

#include <gw2formats/base.h>

//
// PackFiles with a descriptorType of 4 or 5 use 64-bit offsets instead of 32-bit
// ones. PackFile sets the offset size while it reads a chunk, and the helpers
// that read offsets use it.
//

namespace gw2f {
	namespace pf {
		namespace helpers {

			/** Gets the size of the offsets in the PackFile currently being read.
			*  \return     size_t      Size of one offset, in bytes. */
			GW2FORMATS_API size_t offsetSize( );

			/** Sets the size of offsets for as long as this object exists. */
			GW2FORMATS_API class OffsetSizeScope {
				size_t m_previous;
			public:
				/** Constructor. Sets the size of offsets.
				*  \param[in]  p_size      Size of one offset, in bytes. */
				OffsetSizeScope( size_t p_size );

				/** Destructor. Restores the previous size of offsets. */
				~OffsetSizeScope( );
			};

			/** Reads one offset from the given data, using the current offset size.
			*  \param[in]  p_data      Data to read.
			*  \return     int64       The offset. */
			inline int64 readOffset( const byte* p_data ) {
				if ( offsetSize( ) == sizeof( int64 ) ) {
					return *reinterpret_cast<const int64*>( p_data );
				}
				return *reinterpret_cast<const int32*>( p_data );
			}

			/** Offset helper class, for reading offsets stored in arrays. */
			class Offset {
				int64 m_value;
			public:
				Offset( )
					: m_value( 0 ) {
				}

				const byte* assign( const byte* p_data, size_t p_size ) {
					if ( !p_data ) { throw std::invalid_argument( "p_data must not be null" ); }
					if ( p_size < offsetSize( ) ) { throw std::invalid_argument( "p_size must be large enough to contain one offset." ); }

					m_value = readOffset( p_data );
					return p_data + offsetSize( );
				}

				int64 value( ) const {
					return m_value;
				}
			};

		}; // namespace helpers
	}; // namespace pf
}; // namespace gw2f

#endif // GW2FORMATS_PF_HELPERS_OFFSET_H_INCLUDED
