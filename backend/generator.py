from jinja2 import Environment
from jinja2 import FileSystemLoader

env = Environment(
    loader=FileSystemLoader("templates")
)

def generate_gpio(base_address, gpio_count):

    # gpio.h

    template = env.get_template(
        "gpio_h.j2"
    )

    output = template.render(
        base_address=base_address,
        gpio_count=gpio_count
    )

    with open(
        "generated/gpio.h",
        "w"
    ) as f:

        f.write(output)

    # gpio.c

    template = env.get_template(
        "gpio_c.j2"
    )

    output = template.render()

    with open(
        "generated/gpio.c",
        "w"
    ) as f:

        f.write(output)

    # gpio_test.c

    template = env.get_template(
        "gpio_test_c.j2"
    )

    output = template.render()

    with open(
        "generated/gpio_test.c",
        "w"
    ) as f:

        f.write(output)

    # README

    template = env.get_template(
        "readme.j2"
    )

    output = template.render(
        base_address=base_address,
        gpio_count=gpio_count
    )

    with open(
        "generated/README.md",
        "w"
    ) as f:

        f.write(output)

    return "Success"