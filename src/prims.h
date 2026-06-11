#ifndef INDIA_PRIMS_H
#define INDIA_PRIMS_H

#include <godot_cpp/classes/base_material3d.hpp>
#include <godot_cpp/classes/box_mesh.hpp>
#include <godot_cpp/classes/capsule_mesh.hpp>
#include <godot_cpp/classes/cylinder_mesh.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/sphere_mesh.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>

// Tiny builders for the game's box-and-sphere art style. Everything in the
// world is assembled from these.
namespace godot {
namespace prims {

inline Ref<StandardMaterial3D> mat(Color p_color, double p_alpha = 1.0, bool p_emissive = false) {
	Ref<StandardMaterial3D> m;
	m.instantiate();
	if (p_alpha < 1.0) {
		p_color.a = p_alpha;
		m->set_transparency(BaseMaterial3D::TRANSPARENCY_ALPHA);
	}
	m->set_albedo(p_color);
	m->set_roughness(0.85);
	if (p_emissive) {
		m->set_feature(BaseMaterial3D::FEATURE_EMISSION, true);
		m->set_emission(p_color);
		m->set_emission_energy_multiplier(1.6);
	}
	return m;
}

inline MeshInstance3D *box(Node *p_parent, const Vector3 &p_size, const Vector3 &p_pos, const Color &p_color, double p_alpha = 1.0, bool p_emissive = false) {
	Ref<BoxMesh> mesh;
	mesh.instantiate();
	mesh->set_size(p_size);
	MeshInstance3D *mi = memnew(MeshInstance3D);
	mi->set_mesh(mesh);
	mi->set_material_override(mat(p_color, p_alpha, p_emissive));
	mi->set_position(p_pos);
	p_parent->add_child(mi);
	return mi;
}

inline MeshInstance3D *sphere(Node *p_parent, double p_radius, const Vector3 &p_pos, const Color &p_color, double p_alpha = 1.0, bool p_emissive = false) {
	Ref<SphereMesh> mesh;
	mesh.instantiate();
	mesh->set_radius(p_radius);
	mesh->set_height(p_radius * 2.0);
	MeshInstance3D *mi = memnew(MeshInstance3D);
	mi->set_mesh(mesh);
	mi->set_material_override(mat(p_color, p_alpha, p_emissive));
	mi->set_position(p_pos);
	p_parent->add_child(mi);
	return mi;
}

inline MeshInstance3D *cyl(Node *p_parent, double p_top_r, double p_bottom_r, double p_height, const Vector3 &p_pos, const Color &p_color, double p_alpha = 1.0, bool p_emissive = false) {
	Ref<CylinderMesh> mesh;
	mesh.instantiate();
	mesh->set_top_radius(p_top_r);
	mesh->set_bottom_radius(p_bottom_r);
	mesh->set_height(p_height);
	MeshInstance3D *mi = memnew(MeshInstance3D);
	mi->set_mesh(mesh);
	mi->set_material_override(mat(p_color, p_alpha, p_emissive));
	mi->set_position(p_pos);
	p_parent->add_child(mi);
	return mi;
}

inline MeshInstance3D *capsule(Node *p_parent, double p_radius, double p_height, const Vector3 &p_pos, const Color &p_color) {
	Ref<CapsuleMesh> mesh;
	mesh.instantiate();
	mesh->set_radius(p_radius);
	mesh->set_height(p_height);
	MeshInstance3D *mi = memnew(MeshInstance3D);
	mi->set_mesh(mesh);
	mi->set_material_override(mat(p_color));
	mi->set_position(p_pos);
	p_parent->add_child(mi);
	return mi;
}

} // namespace prims
} // namespace godot

#endif // INDIA_PRIMS_H
