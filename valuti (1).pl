#!/usr/bin/perl

$brarg=@ARGV;
if($brarg<1) {
die "premalku argumenti";
}

%valuti=();
foreach $dat(@ARGV) {
open DAT, "$ARGV[$dat]";
while() {
chomp $_;
@pole=split(' ', $_);
$brpole=@pole;
for($i=0; $i<$brpole; $i++) {
if(($pole[$i] eq "USD") || ($pole[$i] eq "EUR") || ($pole[$i] eq "CHF") || ($pole[$i] eq "KN")) {
if(($pole[$i+1] ne "USD") && ($pole[$i+1] ne "EUR") && ($pole[$i+1] ne "CHF") && ($pole[$i+1] ne "KN")) {
if(!$valuti{$pole[$i]}) {
$valuti{$pole[$i]}=0;
}
$valuti{$pole[$i]} = $valuti{$pole[$i]}+$pole[$i+1];
}
}
}
}
}

$suma=0;
%vrednosti=();
foreach $kluc(keys(%valuti)) {
print "vnesi denarska vrednost za valutata ". $kluc. " ";
$vrednost=;
$vrednosti{$kluc}=$vrednost;
}

foreach $val(keys(%valuti)) {
$suma=$suma+$valuti{$val}*$vrednosti{$val};
}

print "vkupna suma vo MKD: ". $suma. "\n";

print "najdeni valuti: ";
foreach $valuta(keys(%valuti)) {
print $valuta. " ";
}
print "\n";