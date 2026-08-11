#!/usr/bin/env perl
#
#  Copyright (c) 2026 Luc Hondareyte
#
#  SPDX-License-Identifier: MIT 
#
use strict;
use warnings;

my %messages = (
	"test_1.ini" => 'Error: Missing source in "Missing source keyword" section',
	"test_2.ini" => 'Error: Missing destination in "Missing destination keyword" section',
	"test_3.ini" => "Error: test_3.ini[4]: Unknown action \"src\"\nError: Missing source in \"Wrong keyword\" section",
	"test_4.ini" => 'Error: test_4.ini[4]: Invalid section name',
	"test_5.ini" => 'Error: cannot connect foo to bar',
	"test_6.ini" => 'Error: Missing source in "Missing source and destination" section',
	"test_7.ini" => 'Error: Missing destination in "Missing destination" section',
	"test_9.ini" => 'Error: cannot connect capture_2 to playback_2',
	"test10.ini" => 'Error: cannot connect capture_1 to playback_1',
	"test11.ini" => 'Error: Missing source in "Missing right bracket " section'
);

foreach my $file (glob("*.ini")) {
	if ( not defined $messages{$file} ) {
		next;
	}
	my $msg = `../jackctl -f $file 2>&1`;
	chomp $msg;
	if ( $msg ne $messages{$file} ) {
		print STDERR "Regression with $file configuration file";
		print STDERR "\n*** Expected result ***:\n$messages{$file}";
		print STDERR "\n\n***Result ***:\n$msg\n";
		exit 1;
	}
}
print STDOUT "All tests passed.\n"
