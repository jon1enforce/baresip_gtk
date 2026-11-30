# baresip_gtk.py

![Baresip Touch Softphone GUI](ansicht.png)

# 24bit-96kHz high resolution Audio Upgrade 
In ~/.baresip/config: 
 
audio_codecs            L24/96000/2  
ausrc_format            s24_3le  
auplay_format           s24_3le  
auenc_format            s24_3le  
audec_format            s24_3le  
module                  l24.so  
module                  gzrtp.so  
  
In ~/.baresip/accounts:
  
<sip:deinuser@deinedomain>;ptime=2;mediaenc=zrtp;answermode=manual
