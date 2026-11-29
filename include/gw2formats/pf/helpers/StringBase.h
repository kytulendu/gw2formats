// File: gw2formats/pf/helpers/StringBase.h

/*
Copyright (C) 2014-2016 Khralkatorrix <https://github.com/kytulendu>
Copyright (C) 2012 Rhoot <https://github.com/rhoot>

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

#ifndef GW2FORMATS_PF_HELPERS_STRINGBASE_H_INCLUDED
#define GW2FORMATS_PF_HELPERS_STRINGBASE_H_INCLUDED

#include <algorithm>
#include <memory>
#include <string>

#include <gw2formats/base.h>
#include <gw2formats/pf/helpers/Offset.h>
#include <gw2formats/pf/helpers/Ptr.h>
#include <gw2formats/exception/Exception.h>

namespace gw2f {
	namespace pf {
		namespace helpers {

			template <typename TChar>
			class StringBase {
				std::shared_ptr<std::basic_string<TChar>> m_data;
			public:
				StringBase( )
					: m_data( new std::basic_string<TChar> ) {
				}

				StringBase( const byte* p_data, size_t p_size, const byte** po_pointer = nullptr ) {
					auto pointer = assign( p_data, p_size );
					if ( po_pointer ) { *po_pointer = pointer; }
				}

				StringBase( const StringBase& p_other )
					: m_data( p_other.m_data ) {
				}

				~StringBase( ) {
				}

				StringBase& operator=( const StringBase& p_other ) {
					m_data = p_other.m_data;
					return *this;
				}

				const byte* assign( const byte* p_data, size_t p_size ) {
					if ( !p_data ) { throw std::invalid_argument( "p_data must not be null" ); }
					if ( p_size < offsetSize( ) ) { throw std::invalid_argument( "p_size must be large enough to contain one offset." ); }

					auto offset = readOffset( p_data );
					auto pointer = reinterpret_cast<const TChar*>( p_data + offset );
					m_data.reset( new std::basic_string<TChar>( pointer ) );

					return p_data + offsetSize( );
				}

				const TChar* data( ) const {
					return m_data->data( );
				}

				size_t length( ) const {
					return m_data->size( );
				}

			private:
				size_t strlen( const TChar* p_string ) const {
					throw exception::Exception( "Unimplemented StringBase<TChar>::strlen method." );
				}
			};

		}; // namespace helpers
	}; // namespace pf
}; // namespace gw2f

#endif // GW2FORMATS_PF_HELPERS_STRINGBASE_H_INCLUDED
