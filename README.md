# qt-live-kit-config
# qt-live-kit-config

# Tokeny:
livekit-cli create-token --api-key devkey --api-secret secret --join --room test --identity testuser --valid-for 24h

# Serwer:
livekit-server --config livekit.yaml

# Podgląd:
meet.livekit.io

# Tokeny:
arravot@amprop:~/repo/Livekit(main)$ lk token create \
  --api-key APIjfwuZEqjgCqf \
  --api-secret qhuvS6WsVyV5BVjLEf0Yek9virJUAs56wd4llgRgJPV \
  --join \
  --room moja-pokoj \
  --identity user1 \
  --valid-for 24h
valid for (mins): 1440
Token grants:
{
  "identity": "user1",
  "name": "user1",
  "video": {
    "roomJoin": true,
    "room": "moja-pokoj"
  }
}

Project URL: http://localhost:7880
Access token: eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJleHAiOjE3NzkxODc0MzIsImlkZW50aXR5IjoidXNlcjEiLCJpc3MiOiJBUElqZnd1WkVxamdDcWYiLCJuYW1lIjoidXNlcjEiLCJuYmYiOjE3NzkxMDEwMzIsInN1YiI6InVzZXIxIiwidmlkZW8iOnsicm9vbSI6Im1vamEtcG9rb2oiLCJyb29tSm9pbiI6dHJ1ZX19.UN8cTSdGnHBEga4gcto15hdCD7p7Lur28YkcbKMvymI
arravot@amprop:~/repo/Livekit(main)$ lk token create   --api-key APIjfwuZEqjgCqf   --api-secret qhuvS6WsVyV5BVjLEf0Yek9virJUAs56wd4llgRgJPV   --join   --room moja-pokoj   --identity user2   --valid-for 24h
valid for (mins): 1440
Token grants:
{
  "identity": "user2",
  "name": "user2",
  "video": {
    "roomJoin": true,
    "room": "moja-pokoj"
  }
}

Project URL: http://localhost:7880
Access token: eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJleHAiOjE3NzkxODgxMDIsImlkZW50aXR5IjoidXNlcjIiLCJpc3MiOiJBUElqZnd1WkVxamdDcWYiLCJuYW1lIjoidXNlcjIiLCJuYmYiOjE3NzkxMDE3MDIsInN1YiI6InVzZXIyIiwidmlkZW8iOnsicm9vbSI6Im1vamEtcG9rb2oiLCJyb29tSm9pbiI6dHJ1ZX19.CRhDAC1dwJC-u90YTKVITLKRJveiGt1J7Z401_T7LsQ
arravot@amprop:~/repo/Livekit(main)$ 
