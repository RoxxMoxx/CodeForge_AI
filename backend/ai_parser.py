from groq import Groq
from dotenv import load_dotenv
import os
import json

load_dotenv()

client = Groq(
    api_key=os.getenv("GROQ_API_KEY")
)

def parse_prompt(prompt):

    response = client.chat.completions.create(
        model="llama-3.3-70b-versatile",

        messages=[
            {
                "role":"system",
                "content":"""
Convert user request to JSON.

Return ONLY JSON.

Example:

{
  "driver_type":"gpio",
  "gpio_count":64,
  "base_address":"0x48000000",
  "interrupt":true
}
"""
            },

            {
                "role":"user",
                "content":prompt
            }
        ]
    )

    result = (
        response
        .choices[0]
        .message
        .content
    )

    print("GROQ RESPONSE:")
    print(result)

    result = result.replace(
        "```json",
        ""
    )

    result = result.replace(
        "```",
        ""
    )

    result = result.strip()

    print("RESULT FROM GROQ:")
    print(result)

    return result