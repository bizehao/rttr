/************************************************************************************
*                                                                                   *
*   Copyright (c) 2014 - 2018 Axel Menzel <info@rttr.org>                           *
*                                                                                   *
*   This file is part of RTTR (Run Time Type Reflection)                            *
*   License: MIT License                                                            *
*                                                                                   *
*   Permission is hereby granted, free of charge, to any person obtaining           *
*   a copy of this software and associated documentation files (the "Software"),    *
*   to deal in the Software without restriction, including without limitation       *
*   the rights to use, copy, modify, merge, publish, distribute, sublicense,        *
*   and/or sell copies of the Software, and to permit persons to whom the           *
*   Software is furnished to do so, subject to the following conditions:            *
*                                                                                   *
*   The above copyright notice and this permission notice shall be included in      *
*   all copies or substantial portions of the Software.                             *
*                                                                                   *
*   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR      *
*   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,        *
*   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE     *
*   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER          *
*   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,   *
*   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE   *
*   SOFTWARE.                                                                       *
*                                                                                   *
*************************************************************************************/

#include "rttr/detail/misc/flat_map.h"

#include <catch/catch.hpp>

#include <string>

namespace
{

template<typename T>
struct first_character_hash
{
	std::size_t operator()(const T& value) const
	{
		return static_cast<unsigned char>(value.front());
	}
};

}

TEST_CASE("flat_map preserves hash and value order", "[flat_map]")
{
	rttr::detail::flat_map<std::string, int, first_character_hash> values;

	values.insert(std::string{"c"}, 3);
	values.insert(std::string{"a2"}, 2);
	values.insert(std::string{"b"}, 4);
	values.insert(std::string{"a1"}, 1);
	values.insert(std::string{"b"}, 99);

	REQUIRE(values.value_data().size() == 4);
	CHECK(values.value_data()[0] == 2);
	CHECK(values.value_data()[1] == 1);
	CHECK(values.value_data()[2] == 4);
	CHECK(values.value_data()[3] == 3);

	CHECK(*values.find(std::string{"a1"}) == 1);
	CHECK(*values.find(std::string{"a2"}) == 2);
	CHECK(*values.find(std::string{"b"}) == 4);
	CHECK(*values.find(std::string{"c"}) == 3);
}
