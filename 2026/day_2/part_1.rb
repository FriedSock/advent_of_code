# SPDX-License-Identifier: MIT AND LicenseRef-NoAiLicense-Addendum
# SPDX-FileCopyrightText: 2026 Jack Bracewell
#
# This file is licensed under the MIT License with the NoAiLicense Addendum.
# You may use, modify, and distribute this file under the MIT License terms,
# EXCEPT that this file may NOT be used to train, fine-tune, validate, or
# otherwise improve any machine learning, generative AI, large language model
# (LLM), or similar technology, whether existing or yet to be invented.
# See LICENSE for full terms

robot_index = 0
sequence = "roygbv".split('')
program = DATA.read.chomp.split('')

wrap = ->(d) {
  d.positive? ? d : d + 6
}

distance = ->(instruction) do
  waypoint_index = sequence.index(instruction)
  wrap[waypoint_index - robot_index].tap do
    robot_index = waypoint_index
  end
end

puts program.map(&distance).reduce(:+)

__END__
obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro
