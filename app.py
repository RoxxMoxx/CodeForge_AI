import streamlit as st
import os
from backend.code_generator import generate_code
from backend.file_writer import save_generated_files
from backend.zip_manager import create_zip
# ==========================================
# PAGE CONFIG
# ==========================================
st.set_page_config(
    page_title="CodeForge AI",
    page_icon="⚡",
    layout="wide"
)
# ==========================================
# CSS
# ==========================================
st.markdown("""
<style>
.stApp {
    background-color: #0E1117;
}
section[data-testid="stSidebar"] {
    background-color: #111827;
}
.hero-box {
    padding: 35px;
    border-radius: 20px;

    background: #111827;

    border: 1px solid #334155;
}
.hero-title {
    color: #FFFFFF;
    font-size: 56px;
    font-weight: 800;
}
.hero-subtitle {
    color: #38BDF8;
    font-size: 24px;
    font-weight: 700;
}
.hero-tagline {
    color: #CBD5E1;
    font-size: 18px;
}
div.stButton > button {
    width: 100%;
    height: 75px;
    border-radius: 12px;

    background: #1E293B;

    border: 1px solid #334155;

    color: white;

    font-size: 18px;
    font-weight: 600;
}
div.stDownloadButton > button {
    width: 100%;
    height: 60px;
    border-radius: 12px;
    border: none;
    font-size: 18px;
    font-weight: bold;
    color: white;
    background: linear-gradient(
        90deg,
        #0066ff,
        #00d4ff
    );
  
}
h1,h2,h3,h4,h5,h6 {
    color: white !important;
}


            
</style>
""", unsafe_allow_html=True)
# ==========================================
# SIDEBAR
# ==========================================
with st.sidebar:
    st.image(
        "logo.png",
        width=180
    )
    st.success(
        "CodeForge AI v1.0"
    )
    st.markdown("""
    ### AutoSilica AI Platform
    - CodeForge AI
    - Validation Studio
    - Report Intelligence
    - Lab Automation

    """)
    st.markdown("### Quick Start")

    if st.button("⚡ GPIO Template"):
        st.session_state.prompt_text = "Generate a GPIO driver"
        st.rerun()

    if st.button("⚡ SPI Template"):
        st.session_state.prompt_text = "Generate a SPI driver"
        st.rerun()

    if st.button("⚡ UART Template"):
        st.session_state.prompt_text = "Generate a UART driver"
        st.rerun()

    if st.button("⚡ Validation Template"):
        st.session_state.prompt_text = "Generate a validation suite"
        st.rerun()

    st.markdown("""
    ### Roadmap

    🔹 I2C
    🔹 PCIe
    🔹 BMS
    🔹 Register Spec Upload
    🔹 Excel → Driver Generation
    """)
# ==========================================
# HERO SECTION
# ==========================================
logo_col, text_col = st.columns([1,5])
with logo_col:
    st.image(
        "logo.png",
        width=140
    )
with text_col:
    st.markdown("""
    <div class="hero-box">
    <div class="hero-title">
    ⚡ CodeForge AI
    </div>
    <div class="hero-subtitle">
    Turning Specifications into Production-Ready Code
    </div>
    <div class="hero-tagline">
    The Code Generation Engine of AutoSilica AI
    </div>
    </div>
    """,
    unsafe_allow_html=True)
st.write("")
# ==========================================
# METRICS
# ==========================================
m1,m2,m3,m4 = st.columns(4)
m1.metric(
    "Supported IPs",
    "GPIO"
)
m2.metric(
    "Generated Files",
    "4+"
)
m3.metric(
    "AI Engine",
    "Llama 3.3"
)
m4.metric(
    "Output",
    "ZIP Package"
)
st.write("")
# ==========================================
# FEATURE CARDS
# ==========================================
if "prompt_text" not in st.session_state:
    st.session_state.prompt_text = ""

c1,c2,c3 = st.columns(3)
c4,c5,c6 = st.columns(3)

with c1:
    if st.button("GPIO"):
        st.session_state.prompt_text = """
Generate a production-quality GPIO driver

64 GPIO pins
Base address 0x48000000

Interrupt support
Pull-up support
Pull-down support
Debounce support

Generate:
gpio.h
gpio.c
gpio_test.c
README.md
"""
        st.rerun()

with c2:
    if st.button("SPI"):
        st.session_state.prompt_text = """
Generate a production-quality SPI driver

Base address 0x50000000

4 Chip Selects
DMA Support
Interrupt Support

Generate:
spi.h
spi.c
spi_test.c
README.md
"""
        st.rerun()

with c3:
    if st.button("UART"):
        st.session_state.prompt_text = """
Generate a production-quality UART driver

Base address 0x60000000

TX/RX Support
FIFO Support
Interrupt Support

Generate:
uart.h
uart.c
uart_test.c
README.md
"""
        st.rerun()

with c4:
    if st.button("I2C"):
        st.session_state.prompt_text = """
Generate a production-quality I2C driver

Master + Slave Support

Generate:
i2c.h
i2c.c
i2c_test.c
README.md
"""
        st.rerun()

with c5:
    if st.button("PCIe"):
        st.session_state.prompt_text = """
Generate a PCIe validation suite

TLP Validation
LTSSM Validation
Link Training

Generate:
pcie_validation.yaml
pcie_test_plan.md
pcie_test.c
"""
        st.rerun()

with c6:
    if st.button("Validation"):
        st.session_state.prompt_text = """
Generate GPIO validation suite

Input Validation
Output Validation
Interrupt Validation

Generate:
gpio_validation.yaml
gpio_test_plan.md
gpio_test.c
"""
        st.rerun()
# ==========================================
# PROMPT
# ==========================================
st.subheader("🚀 AI Generation Console")
st.caption("Generate production-quality embedded software")
prompt = st.text_area(
    "AI Requirements",
    value=st.session_state.prompt_text,
    height=300
)
# ==========================================
# GENERATE
# ==========================================
if st.button("⚡ Generate Package"):
    if not prompt.strip():
        st.warning(
            "Please enter requirements."
        )
    else:
        try:
            with st.spinner(
                "Generating enterprise code package..."
            ):
                result = generate_code(
                    prompt
                )
                saved_files = (
                    save_generated_files(
                        result
                    )
                )
                zip_file = create_zip()
                
            st.success(
                "✅ Package Generated Successfully"
            )
            st.subheader(
                "📦 Download Package"
            )
            with open(
                zip_file,
                "rb"
            ) as f:
                st.download_button(
                    "⬇ Download Generated Package",
                    f,
                    "GPIO_PACKAGE.zip"
                )
            st.markdown("---")
            st.subheader(
                "📄 Generated Files"
            )
            for file_path in saved_files:
                filename = os.path.basename(
                    file_path
                )
                st.write(
                    "✅",
                    filename
                )
                try:
                    with open(
                        file_path,
                        "r",
                        encoding="utf-8",
                        errors="ignore"
                    ) as fp:
                        content = fp.read()
                    with st.expander(
                        filename
                    ):
                        st.code(
                            content
                        )
                except:
                    pass
        except Exception as e:
            st.error(
                f"Generation failed: {e}"
            )
# ==========================================
# FOOTER
# ==========================================
st.markdown("---")
st.markdown(
"""
<center>
<h4>AutoSilica AI Platform</h4>
Validation Intelligence • Code Generation • Lab Automation
<p style="color:gray;">
CodeForge AI v1.0
</p>
</center>
""",
unsafe_allow_html=True
)