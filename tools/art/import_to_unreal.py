"""Puts the models, textures and sounds into the project and builds their materials. Runs inside Unreal:

    UnrealEditor-Cmd Radici.uproject -run=pythonscript -script="tools/art/import_to_unreal.py --art DIR" -EnablePlugins=PythonScriptPlugin

DIR has the folders Models, Creatures, Textures and Sounds made by the other scripts here (see README.md).
--only textures materials models creatures sounds   does just those steps.
"""

import argparse
import os
import shlex
import sys

import unreal

ROOT = "/Game/Era1"
mel = unreal.MaterialEditingLibrary
library = unreal.EditorAssetLibrary
tools = unreal.AssetToolsHelpers.get_asset_tools()
problems = []


def say(text):
    unreal.log("ART " + text)


def wrong(text):
    problems.append(text)
    unreal.log_error("ART " + text)


def bring_in(path, folder, options=None, factory=None):
    task = unreal.AssetImportTask()
    task.filename = path
    task.destination_path = folder
    task.automated = True
    task.replace_existing = True
    task.save = False
    if options:
        task.options = options
    if factory:
        task.factory = factory
    tools.import_asset_tasks([task])
    name = os.path.splitext(os.path.basename(path))[0]
    asset = unreal.load_asset("%s/%s.%s" % (folder, name, name))
    if asset:
        # Unreal notes where a file came from. Its name is enough: the folders of whoever runs this stay private.
        asset.get_editor_property("asset_import_data").scripted_add_filename(os.path.basename(path), 0, "")
    else:
        wrong("could not import " + path)
    return asset


def files_in(folder, ending):
    return sorted(os.path.join(folder, name) for name in os.listdir(folder) if name.lower().endswith(ending)) if os.path.isdir(folder) else []


# ---------------------------------------------------------------------------------------------------
# Textures and sounds
# ---------------------------------------------------------------------------------------------------
SMOOTH = ("T_Clouds_M",)  # seen very large: the usual compression would show as little squares
ALWAYS_SHARP = ("T_Stars", "T_Clouds", "T_Litter", "T_Soil", "T_Patches", "T_Water")  # laid by place and not by model: the engine can't tell how close they are


def textures(folder):
    for path in files_in(folder, ".png"):
        made = bring_in(path, ROOT + "/Textures")
        if not made:
            continue
        name = made.get_name()
        kind = name.rsplit("_", 1)[-1]
        if kind == "N":
            made.set_editor_property("srgb", False)
            made.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        elif kind == "M":
            made.set_editor_property("srgb", False)
            made.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_BC7 if name in SMOOTH else unreal.TextureCompressionSettings.TC_MASKS)
        made.set_editor_property("never_stream", name.startswith(ALWAYS_SHARP))
        if name == "T_Stars":
            made.set_editor_property("address_x", unreal.TextureAddress.TA_CLAMP)
            made.set_editor_property("address_y", unreal.TextureAddress.TA_CLAMP)
        library.save_loaded_asset(made, False)
        say("texture %s" % name)


LOOPS = ("amb_", "voice_hollo_hum", "mus_hunted")


def sounds(folder):
    for path in files_in(folder, ".wav"):
        made = bring_in(path, ROOT + "/Sounds")
        if made:
            made.set_editor_property("looping", made.get_name().startswith(LOOPS))
            library.save_loaded_asset(made, False)
            say("sound %s %.1f s" % (made.get_name(), made.get_editor_property("duration")))


# ---------------------------------------------------------------------------------------------------
# Materials
# ---------------------------------------------------------------------------------------------------
class Graph:
    """Just enough to write a material as a few lines of shader code with named inputs."""

    def __init__(self, name, **settings):
        path = ROOT + "/Materials"
        if library.does_asset_exist("%s/%s" % (path, name)):
            self.material = unreal.load_asset("%s/%s" % (path, name))
            mel.delete_all_material_expressions(self.material)
        else:
            self.material = tools.create_asset(name, path, unreal.Material, unreal.MaterialFactoryNew())
        for key, value in settings.items():
            self.material.set_editor_property(key, value)
        self.y = 0

    def node(self, kind, **settings):
        self.y += 160
        made = mel.create_material_expression(self.material, getattr(unreal, "MaterialExpression" + kind), -900, self.y)
        for key, value in settings.items():
            made.set_editor_property(key, value)
        return made

    def link(self, source, target, pin):
        node, output = source if isinstance(source, tuple) else (source, "")
        if not mel.connect_material_expressions(node, output, target, pin):
            wrong("%s: no link to %s" % (self.material.get_name(), pin))

    def number(self, name, value):
        return self.node("ScalarParameter", parameter_name=name, default_value=value)

    def color(self, name, *value):
        return self.node("VectorParameter", parameter_name=name, default_value=unreal.LinearColor(*value))

    def world(self, name):
        made = self.node("CollectionParameter")
        made.set_editor_property("collection", unreal.load_asset(ROOT + "/Materials/MPC_World"))
        made.set_editor_property("parameter_name", name)
        return made

    def code(self, text, size, **inputs):
        made = self.node("Custom", code=text.strip(), output_type=getattr(unreal.CustomMaterialOutputType, "CMOT_FLOAT%d" % size), description="code")
        pins = []
        for name in inputs:
            pin = unreal.CustomInput()
            pin.set_editor_property("input_name", name)
            pins.append(pin)
        made.set_editor_property("inputs", pins)
        for name, source in inputs.items():
            self.link(source, made, name)
        return made

    def picture(self, name, uv=None, parameter=None):
        asset = unreal.load_asset("%s/Textures/%s" % (ROOT, name))
        made = self.node("TextureSampleParameter2D" if parameter else "TextureSample")
        if parameter:
            made.set_editor_property("parameter_name", parameter)
        made.set_editor_property("texture", asset)
        kind = name.rsplit("_", 1)[-1]
        sampler = unreal.MaterialSamplerType
        made.set_editor_property("sampler_type", sampler.SAMPLERTYPE_NORMAL if kind == "N" else sampler.SAMPLERTYPE_LINEAR_COLOR if name in SMOOTH else sampler.SAMPLERTYPE_MASKS if kind == "M" else sampler.SAMPLERTYPE_COLOR)
        if uv:
            self.link(uv, made, "UVs")
        return made

    def out(self, **properties):
        for name, source in properties.items():
            node, output = source if isinstance(source, tuple) else (source, "")
            if not mel.connect_material_property(node, output, getattr(unreal.MaterialProperty, "MP_" + name.upper())):
                wrong("%s: no output %s" % (self.material.get_name(), name))

    def done(self, *uses):
        for use in uses:
            self.material.set_editor_property("used_with_" + use, True)
        mel.recompile_material(self.material)
        library.save_loaded_asset(self.material, False)
        say("material " + self.material.get_name())


def instance(name, parent, numbers=None, pictures=None, colors=None):
    path = ROOT + "/Materials"
    made = unreal.load_asset("%s/%s" % (path, name)) if library.does_asset_exist("%s/%s" % (path, name)) else \
        tools.create_asset(name, path, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(made, unreal.load_asset("%s/%s" % (path, parent)))
    for key, value in (numbers or {}).items():
        mel.set_material_instance_scalar_parameter_value(made, key, value)
    for key, value in (pictures or {}).items():
        mel.set_material_instance_texture_parameter_value(made, key, unreal.load_asset("%s/Textures/%s" % (ROOT, value)))
    for key, value in (colors or {}).items():
        mel.set_material_instance_vector_parameter_value(made, key, unreal.LinearColor(*value))
    library.save_loaded_asset(made, False)
    say("instance " + name)


def world_numbers():
    """What the game changes everywhere at once: wind, night, frost, how high the water stands, and where the player and the camera are."""
    path = ROOT + "/Materials/MPC_World"
    made = unreal.load_asset(path) if library.does_asset_exist(path) else \
        tools.create_asset("MPC_World", ROOT + "/Materials", unreal.MaterialParameterCollection, unreal.MaterialParameterCollectionFactoryNew())
    far = unreal.LinearColor(0.0, 0.0, -1000000.0, 0.0)
    for kind, struct, wanted in (("scalar_parameters", unreal.CollectionScalarParameter, (("Wind", 1.0), ("Night", 0.0), ("Frost", 0.0), ("Water", -1000000.0))),
                                 ("vector_parameters", unreal.CollectionVectorParameter, (("Player", far), ("Eye", far)))):
        # Those already there keep their identity: the materials know them by it.
        entries = list(made.get_editor_property(kind))
        known = [str(entry.get_editor_property("parameter_name")) for entry in entries]
        for name, value in wanted:
            if name not in known:
                entry = struct()
                entry.set_editor_property("parameter_name", name)
                entry.set_editor_property("default_value", value)
                entries.append(entry)
        made.set_editor_property(kind, entries)
    library.save_loaded_asset(made, False)


WATER = dict(color=(0.012, 0.013, 0.010), roughness=0.055, specular=0.5)  # still water, seen from above


def ripples(g, place):
    """Two rows of small waves that cross each other, in the directions of the world."""
    time = g.node("Time")
    one = g.picture("T_Water_N", g.code("return P.xy / 310.0 + T * float2(0.035, 0.012);", 2, P=place, T=time))
    two = g.picture("T_Water_N", g.code("return P.yx / 170.0 + T * float2(-0.018, 0.041);", 2, P=place, T=time))
    return g.code("return normalize(float3((A.xy + B.xy) * Amount * Wind, 1.0));", 3, A=(one, "RGB"), B=(two, "RGB"), Amount=g.number("Waves", 0.16), Wind=g.world("Wind"))


def materials():
    world_numbers()
    blend, shading = unreal.BlendMode, unreal.MaterialShadingModel

    # Anything solid: the color painted on the model, times the grain of what it is made of.
    g = Graph("M_Surface")
    uv = g.code("return UV * Tiling;", 2, UV=g.node("TextureCoordinate"), Tiling=g.number("Tiling", 1.0))
    wide = g.code("return UV * 0.37 + 0.31;", 2, UV=uv)
    paint, grain, bumps, spots = g.node("VertexColor"), g.picture("T_Stone_M", uv, "Detail"), g.picture("T_Stone_N", uv, "Normal"), g.picture("T_Stone_M", wide, "DetailWide")
    color = g.code("""
float3 c = pow(max(Paint, 0.0), 2.2) * lerp(1.0, Grain.r * 2.0, Amount) * lerp(1.0, Wide.r * 2.0, Amount * 0.6);
float spot = smoothstep(1.0 - Alpha * 0.62, 1.05 - Alpha * 0.62, Wide.b) * Lichen;
float3 crust = lerp(float3(0.34, 0.36, 0.26), float3(0.42, 0.27, 0.055), smoothstep(0.45, 0.6, Wide.r));
return lerp(c, crust * (0.5 + Grain.r), spot * 0.85);
""", 3, Paint=(paint, ""), Alpha=(paint, "A"), Grain=(grain, "RGB"), Wide=(spots, "RGB"), Amount=g.number("DetailAmount", 1.0), Lichen=g.number("Lichen", 0.0))
    g.out(base_color=color, roughness=g.code("return saturate(Grain.g * Scale + Add);", 1, Grain=(grain, "RGB"), Scale=g.number("RoughnessScale", 1.0), Add=g.number("RoughnessAdd", 0.0)),
          normal=g.code("return normalize(float3(N.xy * Amount, N.z));", 3, N=(bumps, "RGB"), Amount=g.number("NormalAmount", 1.0)), specular=g.number("Specular", 0.35))
    g.done("instanced_static_meshes", "skeletal_mesh", "nanite")
    instance("MI_Stone", "M_Surface", {"Lichen": 1.0})
    of = lambda name: {"Detail": name + "_M", "DetailWide": name + "_M", "Normal": name + "_N"}
    instance("MI_Wood", "M_Surface", {"Tiling": 1.0}, of("T_Wood"))
    instance("MI_Hide", "M_Surface", {"Tiling": 1.6, "NormalAmount": 0.8}, of("T_Hide"))
    instance("MI_Earth", "M_Surface", {"Tiling": 1.2}, of("T_Soil"))
    instance("MI_Bone", "M_Surface", {"DetailAmount": 0.5, "NormalAmount": 0.3, "RoughnessAdd": -0.2}, of("T_Hide"))
    instance("MI_Shell", "M_Surface", {"DetailAmount": 0.4, "NormalAmount": 0.15, "RoughnessAdd": -0.55, "Specular": 0.6}, of("T_Hide"))
    instance("MI_Berry", "M_Surface", {"DetailAmount": 0.1, "NormalAmount": 0.0, "RoughnessAdd": -0.45, "Specular": 0.5}, of("T_Hide"))
    instance("MI_Skin", "M_Surface", {"Tiling": 7.0, "DetailAmount": 0.25, "NormalAmount": 0.25, "RoughnessAdd": -0.18, "Specular": 0.4}, of("T_Hide"))
    instance("MI_Far", "M_Surface", {"Tiling": 1.0, "DetailAmount": 0.6, "NormalAmount": 0.6, "Specular": 0.1}, of("T_Soil"))

    # Leaves and grass: light comes through, and the wind moves whatever the alpha says is loose.
    sway = """
float2 dir = normalize(float2(0.85, 0.52));
float gust = 0.5 + 0.5 * sin(dot(P.xy, dir) * 0.0042 - T * 1.35 + sin(dot(P.xy, float2(-0.0031, 0.0052)) + T * 0.31) * 1.7);
float quick = sin(T * 5.1 + P.x * 0.031 + P.y * 0.043) * 0.6 + sin(T * 8.3 + P.x * 0.071) * 0.4;
float push = Loose * Sway * Wind;
float3 move = float3(dir * push * (0.30 + 1.1 * gust) + float2(-dir.y, dir.x) * push * 0.28 * quick, -push * (0.10 + 0.32 * gust));

// Stems bend away from the player's legs...
float2 off = P.xy - Player.xy;
float close = saturate(1.0 - length(off) / 70.0) * step(abs(P.z - Player.z), 260.0);
move += float3(normalize(off + 0.01) * close * 34.0, -close * 26.0) * Loose;

// ...and a whole tuft leans out of the way of the camera that looks at the player.
float3 way = Player.xyz - Eye.xyz;
float along = clamp(dot(Root.xy - Eye.xy, way.xy) / max(dot(way.xy, way.xy), 1.0), 0.0, 0.94);
float2 aside = Root.xy - (Eye.xy + way.xy * along);
float room = saturate(1.0 - length(aside) / 150.0) * step(dot(way, way), 1000000.0) * smoothstep(0.04, 0.60, Loose);
move += float3(normalize(aside + 0.01) * room * 130.0, -room * 45.0);

// What stands right in front of the lens ducks, unless the camera lies in the grass as in the film.
float low = (1.0 - smoothstep(120.0, 250.0, length(Root.xy - Eye.xy))) * smoothstep(60.0, 120.0, Eye.z - Root.z) * step(dot(way, way), 1000000.0);
move.z -= max(P.z - Root.z, 0.0) * 0.86 * low * Duck;
return move;
"""
    g = Graph("M_Leaf", two_sided=True, shading_model=shading.MSM_TWO_SIDED_FOLIAGE)
    paint = g.node("VertexColor")
    place = g.node("WorldPosition", world_position_shader_offset=unreal.WorldPositionIncludedOffsets.WPT_EXCLUDE_ALL_SHADER_OFFSETS)
    root = g.node("TransformPosition", transform_source_type=unreal.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_INSTANCE, transform_type=unreal.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_WORLD)
    g.link(g.node("Constant3Vector"), root, "")
    color = g.code("""
float3 c = pow(max(Paint, 0.0), 2.2) * lerp(0.82, 1.18, frac(sin(dot(floor(P.xy / 130.0), float2(12.99, 78.23))) * 43758.5)) * Tint;
float rime = Frost * saturate(0.35 + Loose * 0.9) * (0.55 + 0.45 * sin(P.x * 0.9 + P.z * 1.7) * sin(P.y * 1.1 - P.z * 0.8));
return lerp(c, float3(0.50, 0.54, 0.58), saturate(rime) * 0.56);
""", 3, Paint=(paint, ""), Loose=(paint, "A"), P=place, Frost=g.world("Frost"), Tint=g.color("Tint", 1, 1, 1, 1))
    g.out(base_color=color, subsurface_color=g.code("return C * float3(0.62, 0.60, 0.34);", 3, C=color), roughness=g.number("Roughness", 0.78), specular=g.number("Specular", 0.16),
          world_position_offset=g.code(sway, 3, P=place, T=g.node("Time"), Loose=(paint, "A"), Sway=g.number("Sway", 7.0), Wind=g.world("Wind"), Player=g.world("Player"), Eye=g.world("Eye"),
                                       Root=root, Duck=g.number("Duck", 0.0)))
    g.done("instanced_static_meshes", "skeletal_mesh")
    instance("MI_Leaf", "M_Leaf", {"Sway": 6.0})
    instance("MI_Grass", "M_Leaf", {"Sway": 8.0})
    instance("MI_Reed", "M_Leaf", {"Sway": 22.0, "Duck": 1.0})

    # Hair and fur: ribbons, seen from both sides.
    g = Graph("M_Hair", two_sided=True)
    paint = g.node("VertexColor")
    g.out(base_color=g.code("return pow(max(Paint, 0.0), 2.2) * (0.72 + 0.56 * abs(frac(UV.x * 2.0) - 0.5) * 2.0);", 3, Paint=(paint, ""), UV=g.node("TextureCoordinate")), roughness=g.number("Roughness", 0.72), specular=g.number("Specular", 0.22))
    g.done("skeletal_mesh", "instanced_static_meshes")
    instance("MI_Fur", "M_Hair", {"Roughness": 0.88, "Specular": 0.10})
    instance("MI_Hair", "M_Hair", {"Roughness": 0.58, "Specular": 0.30})

    # Eyes: wet, and an animal's shine at night.
    g = Graph("M_Eye")
    paint = g.node("VertexColor")
    g.out(base_color=g.code("return pow(max(Paint, 0.0), 2.2);", 3, Paint=(paint, "")), roughness=g.number("Roughness", 0.07), specular=g.number("Specular", 0.6),
          emissive_color=g.code("return float3(1.0, 0.86, 0.34) * Shine * Night * Glow;", 3, Shine=(paint, "A"), Night=g.world("Night"), Glow=g.number("Glow", 2.4)))
    g.done("skeletal_mesh")

    # Mud lying on the ground, with a broken edge.
    g = Graph("M_Mud", blend_mode=blend.BLEND_MASKED)
    uv = g.node("TextureCoordinate")
    paint, grain, bumps = g.node("VertexColor"), g.picture("T_Soil_M", uv), g.picture("T_Soil_N", uv)
    g.out(base_color=g.code("return pow(max(Paint, 0.0), 2.2) * lerp(1.0, Grain.r * 2.0, 0.9);", 3, Paint=(paint, ""), Grain=(grain, "RGB")),
          roughness=g.code("return lerp(0.72, 0.16, saturate(Grain.b * 0.75 + (0.20 - Paint.r) * 3.0));", 1, Paint=(paint, ""), Grain=(grain, "RGB")),
          normal=(bumps, "RGB"), specular=g.number("Specular", 0.5),
          opacity_mask=g.code("return saturate(Alpha * 1.5 + (Grain.r - 0.5) * 2.2 * (1.0 - Alpha) - 0.05 * Grain.g);", 1, Alpha=(paint, "A"), Grain=(grain, "RGB")))
    g.done("instanced_static_meshes")

    # The plain. Vertex color: red = mud, green = bare earth, blue = how dry the grass is.
    g = Graph("M_Ground")
    place, paint = g.node("WorldPosition"), g.node("VertexColor")
    uv = g.code("return P.xy / 240.0;", 2, P=place)
    wide_uv = g.code("return float2(P.x * 0.94 - P.y * 0.34, P.x * 0.34 + P.y * 0.94) / 830.0;", 2, P=place)
    litter, litter_wide, litter_bumps = g.picture("T_Litter", uv), g.picture("T_Litter", wide_uv), g.picture("T_Litter_N", uv)
    soil, soil_bumps = g.picture("T_Soil_M", uv), g.picture("T_Soil_N", uv)
    patches = g.picture("T_Patches_M", g.code("return P.xy / 5200.0;", 2, P=place))
    mix = g.code("""
float mud = smoothstep(0.35, 0.65, Paint.r + (Soil.r - 0.5) * 0.9);
float bare = smoothstep(0.35, 0.65, Paint.g + (Soil.r - 0.5) * 0.9 + (Patches.g - 0.62) * 0.7);
return float2(max(bare, mud), mud);
""", 2, Paint=(paint, ""), Soil=(soil, "RGB"), Patches=(patches, "RGB"))
    # The ground is made of big triangles: where it goes under the water they would cut the shore along straight lines. So the last centimeters
    # above the water are drawn as water already, and the grain of the soil says where that begins. X = water, Y = wet ground next to it.
    shore = g.code("""
float high = P.z - Water;
float begin = 1.0 + 4.0 * saturate((Soil.r - 0.5) * 2.5 + 0.5);
return float2(1.0 - smoothstep(begin - 1.0, begin + 0.6, high), 1.0 - smoothstep(begin, begin + 9.0, high));
""", 2, P=place, Water=g.world("Water"), Soil=(soil, "RGB"))
    waves = g.node("Transform", transform_source_type=unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_WORLD, transform_type=unreal.MaterialVectorCoordTransform.TRANSFORM_TANGENT)
    g.link(ripples(g, place), waves, "")
    color = g.code("""
float3 grass = lerp(Litter, Wide, 0.45) * lerp(0.62, 1.42, Patches.r);
grass *= lerp(float3(0.86, 1.10, 0.72), float3(1.22, 1.06, 0.80), saturate(Paint.b * 0.5 + Patches.b * 0.8 - 0.1));
float3 earth = float3(0.105, 0.076, 0.050) * Soil.r * 2.0 * lerp(0.8, 1.2, Patches.r);
float3 mud = float3(0.050, 0.040, 0.029) * Soil.r * 2.0;
// Frost sits on the blades and not between them, thicker in the hollows: never a white sheet.
float rime = Frost * smoothstep(0.03, 0.15, dot(Litter, 0.3333)) * lerp(0.45, 1.0, smoothstep(0.38, 0.62, Patches.g)) * (1.0 - Mix.y);
float3 ground = lerp(lerp(lerp(grass, earth, Mix.x), mud, Mix.y), float3(0.44, 0.48, 0.52), rime * lerp(0.46, 0.14, Mix.x)) * Tint;
return lerp(ground * (1.0 - 0.45 * Shore.y), Water, Shore.x);
""", 3, Shore=shore, Water=g.color("WaterColor", *WATER["color"], 1), Frost=g.world("Frost"), Litter=(litter, "RGB"), Wide=(litter_wide, "RGB"), Patches=(patches, "RGB"), Paint=(paint, ""), Soil=(soil, "RGB"), Mix=mix, Tint=g.color("Tint", 1, 1, 1, 1))
    g.out(base_color=color, normal=g.code("return normalize(lerp(lerp(Grass, Earth, Mix.x), Waves, Shore.x));", 3, Grass=(litter_bumps, "RGB"), Earth=(soil_bumps, "RGB"), Mix=mix, Waves=waves, Shore=shore),
          roughness=g.code("return lerp(lerp(0.92, lerp(0.62, 0.14, Soil.b), Mix.y), Water, Shore.x);", 1, Soil=(soil, "RGB"), Mix=mix, Shore=shore, Water=g.number("WaterRoughness", WATER["roughness"])),
          specular=g.code("return lerp(lerp(0.12, 0.5, Mix.y), Water, Shore.x);", 1, Mix=mix, Shore=shore, Water=g.number("WaterSpecular", WATER["specular"])))
    g.done()

    # Still and slow water: dark, and it carries the sky.
    g = Graph("M_Water", tangent_space_normal=False)
    g.out(base_color=g.color("Color", *WATER["color"], 1), roughness=g.number("Roughness", WATER["roughness"]), specular=g.number("Specular", WATER["specular"]), normal=ripples(g, g.node("WorldPosition")))
    g.done()

    # A dome around the camera for the stars and the clouds; the blue behind them is the engine's own sky.
    g = Graph("M_Sky", two_sided=True, blend_mode=blend.BLEND_TRANSLUCENT, shading_model=shading.MSM_UNLIT, use_translucency_vertex_fog=False, compute_fog_per_pixel=False, disable_depth_test=False)
    look, time = g.node("CameraVectorWS"), g.node("Time")
    stars = g.picture("T_Stars", g.code("float3 d = -V; d = float3(d.x, d.y * 0.94 - d.z * 0.34, d.y * 0.34 + d.z * 0.94); d.z = max(d.z, -0.3); return d.xy / (1.0 + d.z) * 0.5 + 0.5;", 2, V=look))
    clouds = g.picture("T_Clouds_M", g.code("float3 d = -V; return d.xy / (max(d.z, 0.0) + 0.16) * 0.16 + T * float2(0.00115, 0.0006) + 0.2;", 2, V=look, T=time))
    wisps = g.picture("T_Clouds_M", g.code("float3 d = -V; return d.yx / (max(d.z, 0.0) + 0.16) * 0.83 + T * float2(0.0031, 0.0042) + 0.6;", 2, V=look, T=time))
    sky = g.code("""
float up = -V.z;
float thick = saturate(Cloud.r * 0.75 + Cloud.g * 0.55);
thick = saturate(thick + (Wisps.b - 0.5 + (Wisps.r - 0.3) * 0.5) * 1.5 * thick * (1.0 - thick));
float cloud = thick * smoothstep(0.015, 0.20, up) * CloudAmount;
float3 star = Star * Stars * smoothstep(0.02, 0.30, up) * (1.0 - cloud);
float toSun = saturate(dot(-V, normalize(SunWay)));
float3 lit = CloudColor * (0.72 + 0.28 * Cloud.b) + SunColor * (pow(toSun, 6.0) * 0.55 + pow(toSun, 60.0) * 1.2);
return float4(star + lit * cloud, saturate(cloud * 0.9));
""", 4, V=look, Cloud=(clouds, "RGB"), Wisps=(wisps, "RGB"), Star=(stars, "RGB"), Stars=g.number("Stars", 0.0), CloudAmount=g.number("CloudAmount", 0.55), CloudColor=g.color("CloudColor", 1, 1, 1, 1), SunColor=g.color("SunColor", 1, 0.8, 0.6, 1), SunWay=g.color("SunWay", 0, 0, 1, 0))
    g.out(emissive_color=g.code("return S.rgb / max(S.a, 0.02) * step(0.0001, S.a) * saturate(S.a * 50.0) + S.rgb * (1.0 - saturate(S.a * 50.0)) * 50.0;", 3, S=sky), opacity=g.code("return max(S.a, 0.02 * saturate(dot(S.rgb, 1.0) * 400.0));", 1, S=sky))
    g.done()

    # The small light over things that can be used.
    g = Graph("M_Spark", blend_mode=blend.BLEND_ADDITIVE, shading_model=shading.MSM_UNLIT)
    facing = g.code("return pow(saturate(dot(V, N)), 2.5);", 1, V=g.node("CameraVectorWS"), N=g.node("PixelNormalWS"))
    g.out(emissive_color=g.code("return Color * F * (0.75 + 0.25 * sin(T * 2.6));", 3, Color=g.color("Color", 1.0, 0.55, 0.16, 1), F=facing, T=g.node("Time")))
    g.done()

    # The Immortal: colors chosen in the character editor.
    g = Graph("M_Body")
    g.out(base_color=g.color("Color", 0.5, 0.3, 0.2, 1), roughness=g.number("Roughness", 0.55), specular=g.number("Specular", 0.4))
    g.done()


# ---------------------------------------------------------------------------------------------------
# Models
# ---------------------------------------------------------------------------------------------------
SLOTS = {"Stone": "MI_Stone", "Wood": "MI_Wood", "Hide": "MI_Hide", "Earth": "MI_Earth", "Bone": "MI_Bone", "Shell": "MI_Shell", "Berry": "MI_Berry", "Leaf": "MI_Leaf", "Reed": "MI_Reed",
         "Mud": "M_Mud", "Ground": "MI_Far", "Skin": "MI_Skin", "Fur": "MI_Fur", "Hair": "MI_Hair", "Eye": "M_Eye"}


def material_for(slot, model):
    name = "MI_Grass" if slot == "Leaf" and model.startswith("Grass") else SLOTS.get(slot)
    found = name and unreal.load_asset("%s/Materials/%s" % (ROOT, name))
    if not found:
        wrong("%s has no material for its slot %s" % (model, slot))
    return found


def fbx_options(skeletal):
    ui = unreal.FbxImportUI()
    ui.set_editor_property("automated_import_should_detect_type", False)
    ui.set_editor_property("import_materials", False)
    ui.set_editor_property("import_textures", False)
    ui.set_editor_property("import_animations", False)
    ui.set_editor_property("import_as_skeletal", skeletal)
    ui.set_editor_property("import_mesh", True)
    ui.set_editor_property("mesh_type_to_import", unreal.FBXImportType.FBXIT_SKELETAL_MESH if skeletal else unreal.FBXImportType.FBXIT_STATIC_MESH)
    ui.set_editor_property("create_physics_asset", False)
    data = ui.get_editor_property("skeletal_mesh_import_data" if skeletal else "static_mesh_import_data")
    data.set_editor_property("vertex_color_import_option", unreal.VertexColorImportOption.REPLACE)
    data.set_editor_property("normal_import_method", unreal.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS)
    if not skeletal:
        data.set_editor_property("combine_meshes", True)
        data.set_editor_property("generate_lightmap_u_vs", False)
        data.set_editor_property("auto_generate_collision", False)
    return ui


SOLID = ("Rock", "Ledge", "LoneStone", "Hut")  # the player and the camera can't go through these


def models(folder):
    for path in files_in(folder, ".fbx"):
        made = bring_in(path, ROOT + "/Models", fbx_options(False))
        if not made:
            continue
        name = made.get_name()
        if name.startswith(SOLID):
            made.get_editor_property("body_setup").set_editor_property("collision_trace_flag", unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
        for index, slot in enumerate(made.get_editor_property("static_materials")):
            made.set_material(index, material_for(str(slot.get_editor_property("imported_material_slot_name")), name))
        library.save_loaded_asset(made, False)
        box = made.get_bounding_box()
        say("model %s  from %d %d %d  to %d %d %d  %d triangles" % (name, box.min.x, box.min.y, box.min.z, box.max.x, box.max.y, box.max.z, made.get_num_triangles(0)))


def creatures(folder):
    for path in files_in(folder, ".fbx"):
        made = bring_in(path, ROOT + "/Creatures", fbx_options(True))
        if not made:
            continue
        name = made.get_name()
        slots = []
        for slot in made.get_editor_property("materials"):
            slot.set_editor_property("material_interface", material_for(str(slot.get_editor_property("imported_material_slot_name")), name))
            slots.append(slot)
        made.set_editor_property("materials", slots)
        library.save_loaded_asset(made, False)
        library.save_loaded_asset(made.get_editor_property("skeleton"), False)
        bounds = made.get_bounds()
        say("creature %s  middle %d %d %d  half %d %d %d" % (name, bounds.origin.x, bounds.origin.y, bounds.origin.z, bounds.box_extent.x, bounds.box_extent.y, bounds.box_extent.z))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--art", required=True)
    parser.add_argument("--only", nargs="*", default=["textures", "materials", "models", "creatures", "sounds"])
    options = parser.parse_args(sys.argv[1:])
    # The plain importers: what they do with normals and painted colors is known, and they keep no notes of their own.
    unreal.SystemLibrary.execute_console_command(None, "Interchange.FeatureFlags.Import.FBX 0")
    unreal.SystemLibrary.execute_console_command(None, "Interchange.FeatureFlags.Import.PNG 0")
    steps = {"textures": lambda: textures(os.path.join(options.art, "Textures")), "materials": materials, "models": lambda: models(os.path.join(options.art, "Models")),
             "creatures": lambda: creatures(os.path.join(options.art, "Creatures")), "sounds": lambda: sounds(os.path.join(options.art, "Sounds"))}
    for name in options.only:
        steps[name]()
    say("DONE, %d problems" % len(problems))
    for problem in problems:
        say("PROBLEM " + problem)


main()
