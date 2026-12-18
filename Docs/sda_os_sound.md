#### Sound
##### Beep the speaker
    sys.snd.beep([[num] optional_media_type]);
Initiates system beep. Sound of this function is threated as a notificastion,
unless media type is specified.

Return: None
##### Beep the speaker with callback
    sys.snd.beepC([num] frequency_hz, [num] duration_ms, [str] callback, [[num] optional_media_type]);
Makes sound of given frequency and duration, calls given callback afterwards.
Internally calls sys.snd.beepTime and sys.snd.beepFreq, so calling sys.snd.beep();
will produce tone with frequency nad duration of last sys.snd.beepC call.
If 0 is given as frequency_hz, only callback will be performed afrer given duration.
If empty string is passed as callback, no callback will be performed. 

All beeps are treated as a notification sounds, unless media type is passed (0 - media, 1 - notification).

Return: None
##### Set beep param to default
    sys.snd.beepDef();
Sets beep to its default values.
(1000hz, 250ms)

Return: None
##### Set the duration
    sys.snd.beepTime([num]time (~ms));
Sets lenght of beep.

Return: None
##### Set the frequency
    sys.snd.beepFreq([num]frequency (Hz));
Sets frequency of the beep in Hz in range from 27 to 20000.

Return: None
##### Get if system sound is disabled
    sys.snd.getMute();
Returns system mute

Return: [num]1 if system is on mute.
##### Get if haptics is enabled
    sys.snd.getHaptics();
Returns system haptics

Return: [num]1 if haptics is enabled.
##### Perform haptic feedbach
    sys.snd.haptics([num]time (~ms));
Performs haptic feedback for a given time. (max 1s)

Return: None
