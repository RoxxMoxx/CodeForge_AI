from groq import Groq
from dotenv import load_dotenv
import os

load_dotenv()

client = Groq(
    api_key=os.getenv(
        "GROQ_API_KEY"
    )
)

def generate_code(prompt):

    response = client.chat.completions.create(

        model="llama-3.3-70b-versatile",

        messages=[

            {
                "role":"system",

                "content":"""
Generate production quality code.

Return EXACTLY:

FILE: gpio.h
<code>

FILE: gpio.c
<code>

FILE: gpio_test.c
<code>

FILE: README.md
<content>

Do not use markdown.
Do not use triple backticks.
"""
            },

            {
                "role":"user",
                "content":prompt
            }
        ]
    )

    return (
        response
        .choices[0]
        .message
        .content
    )