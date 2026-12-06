#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "storage/csv_codec.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/storage/csv_codec.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "csv_codec::EscapeField examples") {
	using namespace catalist;
	using namespace catalist::csv_codec;
	EXAMPLE(EscapeField("Odd Taxi"), "\"Odd Taxi\"");
	EXAMPLE(EscapeField("Love, Chunibyo & Other Delusions"), "\"\\\"Love, Chunibyo & Other Delusions\\\"\"");
	EXAMPLE(EscapeField("\"Oshi no Ko\""), "\"\\\"\\\"\\\"Oshi no Ko\\\"\\\"\\\"\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "csv_codec::SplitRecords examples") {
	using namespace catalist;
	using namespace catalist::csv_codec;
	EXAMPLE(SplitRecords("1,a\r\n\n2,b\n"), "{\"1,a\", \"2,b\"}");
	EXAMPLE(SplitRecords("1,\"two\nlines\"\n2,b"), "{\"1,\\\"two\\nlines\\\"\", \"2,b\"}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "csv_codec::SplitFields examples") {
	using namespace catalist;
	using namespace catalist::csv_codec;
	EXAMPLE(SplitFields("1,anime,\"Love, Chunibyo\","), "{\"1\", \"anime\", \"Love, Chunibyo\", \"\"}");
	EXAMPLE(SplitFields("\"say \"\"hi\"\"\""), "{\"say \\\"hi\\\"\"}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "csv_codec::DecodeEntry examples") {
	using namespace catalist;
	using namespace catalist::csv_codec;
	EXAMPLE(DecodeEntry(SplitFields("1,anime,Odd Taxi,,watching,8,5,13,0,0,0,2026-10-01,,"
                         "2026-10-20,2026-10-20 21:30:00,46102,tv")), "{\"Odd Taxi\" watching 5/13, id 1, mal 46102, score 8, TV, started 2026-10-01, updated 2026-10-20, changed 2026-10-20 21:30:00}");
	EXAMPLE(DecodeEntry(SplitFields("1,anime,Odd Taxi")), "std::nullopt");
	EXAMPLE(DecodeEntry(SplitFields("1,anime,Odd Taxi,,watching,11,5,13,0,0,0,,,,,0,")), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "csv_codec::EncodeEntry examples") {
	using namespace catalist;
	using namespace catalist::csv_codec;
	EXAMPLE(EncodeEntry(Entry{.id = 1, .mal_id = 46102, .title = "Odd Taxi", .score = 8, .progress = 5,
                  .total_units = 13, .format = MediaFormat::kTv}), "\"1,anime,Odd Taxi,,watching,8,5,13,0,0,0,,,,,46102,tv\"");
}
